# Tabs and windows

[← Architecture](../../ARCHITECTURE.md)

The app can open several windows. Each holds one or more pages, and each page is a pane that holds terminals. Who does what:

| Piece | File | Job |
|---|---|---|
| `MyTerminalApp` | `include/MyTerminalApp.h`, `src/MyTerminalApp.cpp` | Creates the frames, their containers and their menu bars. Owns every frame in `windows`, one `AppWindow` per frame. Each `AppWindow` holds its frame, its container (`Pages<Pane> *pages`) and the panes shown in that frame (`panes`). The app destroys them all. |
| `Pages<Page>` | `include/widgets/pages/Pages.h`, `src/widgets/pages/Pages.cpp` | Abstract base of both containers. It creates pages, posts and handles close requests, and sends the removal events. It keeps no list of pages. The app uses it as `Pages<Pane>`. |
| `Books<Page>` | `include/widgets/pages/Books.h`, `src/widgets/pages/Books.cpp` | Tabbed container: a `wxAuiNotebook` and a `Pages`. Its style is `TAB_STYLE`: tabs on top, reordering by drag, and a × on the active tab. AUI's default also splits the notebook into panes when a tab is dragged to an edge, closes a tab on middle-click and shows scroll buttons when the tabs overflow; those flags are left out. AUI still scrolls the tab bar to keep the selected tab visible. |
| `SinglePage<Page>` | `include/widgets/pages/SinglePage.h`, `src/widgets/pages/SinglePage.cpp` | One-page container: a `wxPanel` with a sizer and a `Pages`. It is the old single-terminal window, kept for testing. |
| `Pane` | `include/widgets/panes/Pane.h`, `src/widgets/panes/Pane.cpp` | Abstract page: a `wxWindow` that owns its terminals (`terminals`). It forwards focus to its active terminal, closes a terminal when the terminal asks, and closes its active terminal on ⌘W (`closeActive`). |
| `SinglePane` | `include/widgets/panes/SinglePane.h`, `src/widgets/panes/SinglePane.cpp` | A pane that holds exactly one `wxTerminal`. Used with `--single`. |
| `MultiPane` | `include/widgets/panes/MultiPane.h`, `src/widgets/panes/MultiPane.cpp` | The pane of every tab: terminals split into a tree. See [panes.md](panes.md). |
| `wxTerminal` | `src/widgets/terminal/wxTerminal.cpp` | A terminal. When its shell exits, it asks its pane to close it. |
| `WindowDestroyer` | `include/widgets/WindowDestroyer.h`, `src/widgets/WindowDestroyer.cpp` | `std::unique_ptr` deleter that calls `Destroy()`, for every wx window the app or a pane owns. |
| Events | `include/widgets/Events.h` | `EVT_PAGE_CLOSE_REQUEST`, `EVT_PAGE_REMOVED`, `EVT_PAGES_EMPTY`, `EVT_TERMINAL_CLOSE_REQUEST`, and `EVT_TERMINAL_KEY`, `EVT_TERMINAL_SHIFT_CLICK` for [panes](panes.md) |
| Menu ids | `include/Menu.h` | `ID_NEW_TAB`, `ID_NEW_WINDOW`, `ID_CLOSE_PANE`, `ID_SPLIT_STACKED`, `ID_SPLIT_SIDE_BY_SIDE`, `ID_NEXT_TAB`, `ID_PREV_TAB`, `ID_SELECT_TAB_FIRST` … `+8` |

The hierarchy is `MyTerminalApp` → `wxFrame` → `Pages<Pane>` (`Books` or `SinglePage`) → `Pane` → `wxTerminal`.

The container is chosen at run time. By default every window is a `Books<Pane>`. Launched as `./build/myterminal --single` (`MyTerminalApp::SINGLE_PAGE_FLAG`), every window is a `SinglePage<Pane>`. `OnInit` scans `argv` for the flag itself instead of using `wxCmdLineParser`, which would reject options it does not know, such as `-ApplePressAndHoldEnabled NO` (see [known-issues.md](../known-issues.md)). `makePages` creates the container.

## The container contract

A container derives from a wx window and from `Pages<Page>`, and passes itself to `Pages` as that window: `class Books : public wxAuiNotebook, public Pages<Page>`. `Pages` cannot itself be a `wxWindow`, because each container already has one and wx does not support virtual inheritance of `wxWindow`. So it holds the container's window as `self` and binds `EVT_PAGE_CLOSE_REQUEST` on it (wx allows a handler that is not a `wxEvtHandler`; `~Pages` unbinds it). As class templates, their `.cpp` files are included by their headers (see [conventions.md](../conventions.md#files)).

What `MyTerminalApp` calls, all on `Pages<Pane>`:

```cpp
template <typename Concrete, typename... Args>
std::unique_ptr<Concrete> addPage(const wxString &title, Args &&...args);   // make_unique<Concrete>(&self, args...), insertPage, SetFocus
wxWindow &window();                     // the container as a window (self): for the frame's sizer and to match event objects
Page *current();                        // the current page as a Page (currentPage() cast), or null
virtual bool multiplePages() const;     // pure; Books: true, SinglePage: false
void closeCurrent();                    // post a close request for currentPage()
void closeAll();                        // remove currentPage() until there is none, without EVT_PAGES_EMPTY
virtual void selectNext(); virtual void selectPrevious(); virtual void select(std::size_t index);   // no-ops unless overridden (Books)
```

`addPage` takes the concrete page type, because `Page` is the abstract `Pane` and cannot be created. A `static_assert` checks that `Concrete` derives from `Page`. `addPage` is a member template, so it cannot be virtual; it calls the virtual `insertPage` instead.

What a container implements (protected, pure virtual in `Pages`):

| Virtual | `Books` | `SinglePage` |
|---|---|---|
| `insertPage(Page &, title)` | `AddPage(&page, title, true)` | removes the old page if any, adds the new one to the sizer, `Layout()` |
| `detachPage(wxWindow &) → bool` | `GetPageIndex`; if found, `RemovePage` | if it is the page, `Detach` it from the sizer |
| `currentPage() → wxWindow *` | `GetCurrentPage()` | the page, or null |

`Pages::onCloseRequest` handles `EVT_PAGE_CLOSE_REQUEST` (whose event object is the page) with `removePage(page, true)`:
1. `detachPage` removes the page; if the container does not hold it, nothing else happens.
2. The page is hidden, and `EVT_PAGE_REMOVED` is sent with the page as the event object.
3. If `currentPage()` is now null, `EVT_PAGES_EMPTY` is sent with the container as the event object.

## Panes

A `Pane` is a plain `wxWindow`, not a `wxPanel`, whose Tab-key navigation could fight with `wxTerminal`'s `wxWANTS_CHARS`. `Pane` itself lays nothing out: `SinglePane` gives itself a vertical sizer, which re-lays its terminal out when it is resized, and `MultiPane` places its terminals by hand (see [panes.md](panes.md)).

- **Terminals.** `terminals` is a protected `std::vector<std::unique_ptr<wxTerminal, WindowDestroyer>>`; the terminals are child windows of the pane. `SinglePane`'s constructor creates one `wxTerminal` with `std::make_unique`, adds it to the sizer with `1, wxEXPAND`, and moves it into `terminals`.
- **Focus.** `Pages::addPage` and `Books::onPageChanged` focus the page. `Pane::SetFocus` (an override, so it keeps the wx name) forwards to `activeTerminal()`. `activeTerminal()` is pure virtual and returns a pointer, null when the pane has no terminal left; then the pane focuses itself. `SinglePane` returns its one terminal.
- **Closing a terminal.** `wxTerminal::requestClose` posts `EVT_TERMINAL_CLOSE_REQUEST` with itself as the event object. The event is not handled by the terminal, so it goes up to the pane, whose `onTerminalCloseRequest`:
  1. finds the terminal in `terminals`, calls the `terminalRemoved` hook (a no-op in `Pane`; `MultiPane` takes the pane out of its tree), and erases it, which destroys it;
  2. if `terminals` is now empty, posts `EVT_PAGE_CLOSE_REQUEST` with the pane as the event object. That request goes up to the container, which removes the pane as above.

  The handler does not call `Skip()`, so the terminal's request stops at the pane.

## Ownership: removal never destroys

wx deletes a window's children along with it, but the panes belong to the app and the terminals to their pane. These rules keep both true:

1. **A container never destroys a page.** `Books::detachPage` uses `RemovePage`, not `DeletePage`, and `SinglePage::detachPage` detaches the page from its sizer. The page is hidden but is still a child of the container. `Pages::removePage` then sends `EVT_PAGE_REMOVED` *synchronously* (`ProcessWindowEvent`). The app finds the page's window by its parent (the page is still a child of its container, and `findWindow` matches `&pages->window()`), erases the pane from that window's `panes`, and that `std::unique_ptr`'s `WindowDestroyer` calls `Destroy()`. `Destroy()` deletes a child window at once, so the pane is gone before anything else can delete it.
2. **A pane destroys its terminals before wx can.** Destroying a pane destroys its `terminals` member, and each terminal through `Destroy()`, before the `wxWindow` base destructor deletes the remaining children. So each terminal is destroyed once.
3. **Every close takes that path.** The shell exiting, ⌘W, the tab's × and closing a frame all end in the terminal's or the container's removal. So no `panes` list ever holds a window that wx has already deleted, and when the last frame closes every container is empty.

The events need no back-pointers. A `wxCommandEvent` that a window does not handle goes to its parent, and from the top-level frame on to `wxTheApp`. So `EVT_PAGE_REMOVED` sent by the container goes through the frame and reaches the app's handler, which `OnInit` binds once.

Three requests are *posted* (`wxPostEvent`, which copies the event into the handler's queue) instead of handled at once:
- `wxTerminal` posts its close request, so it is never destroyed inside one of its own methods. This also covers a `spawn` failure in the constructor: the request is handled after the pane has stored the terminal.
- A pane posts its own close request once it is empty.
- AUI's × is vetoed (`onTabClose`) and turned into a posted request, so no page is removed while AUI is still handling its own event.

A posted request whose page or terminal is already gone is not found (`detachPage`, or the pane's search of `terminals`) and does nothing.

## Opening

- **Startup.** `OnInit` reads `--single`, binds `EVT_PAGE_REMOVED`, `EVT_PAGES_EMPTY`, New Window and Quit on the app, then calls `newWindow()`.
- **`newWindow()`**:
  1. creates a 600×400 `wxFrame`, and a container from `makePages(frame)`, which it puts in a `wxBoxSizer` through `window()`. The `std::unique_ptr<Pages<Pane>>` is released in that call, so wx owns the container and later deletes it through its `wxWindow`; `Pages` has a virtual destructor;
  2. adds a new menu bar (`makeMenuBar`);
  3. binds the frame's menu ids and its `wxEVT_CLOSE_WINDOW` (`bindMenu`);
  4. shows the frame, stores `AppWindow{frame, pages, panes}` with an empty `panes`, and calls `newPane`.
- **`newPane(pages)`.** It calls `pages.addPage<MultiPane>("bash")`, or `addPage<SinglePane>` with `--single`. The container creates the pane with `std::make_unique` as its own child (the pane creates its terminal), adds it, selects it and focuses it, and returns the `std::unique_ptr`. The app finds the `AppWindow` for `pages` and moves it straight into that window's `panes`, so ownership is never held by a raw pointer. The `std::unique_ptr<MultiPane>` (or `<SinglePane>`) converts to `std::unique_ptr<Pane, WindowDestroyer>` because `WindowDestroyer` can be built from a `std::default_delete`.
- **New Tab (⌘T)** goes to `newTab`. When `pages.multiplePages()` is true, it adds a pane to that frame's container; with `SinglePage` it opens a new window.
- **New Window (⌘N)** calls `newWindow()`.

## Switching

| Menu item | Shortcut | Call |
|---|---|---|
| Next Tab | ⌘} (⌘⇧]) | `selectNext()` (`AdvanceSelection(true)`, wraps around) |
| Previous Tab | ⌘{ (⌘⇧[) | `selectPrevious()` |
| Tab 1–9 | ⌘1–⌘9 | `select(i)`, ignored past the last tab |

`Books::onPageChanged` focuses the newly selected page, and the pane passes the focus to its terminal, so typing goes to it. Background terminals keep reading their shells, because each one registers its own fd with the event loop. They are only not painted until they are shown.

In a wx accelerator, `Ctrl` means Cmd on macOS. Menu accelerators are handled before the focused window sees the key, so ⌘ shortcuts never reach `wxTerminal::processKeyPress`, while the physical Control key still goes to the shell. The next and previous shortcuts are written with the shifted characters `}` and `{`, which is how Cocoa matches ⌘⇧] and ⌘⇧[. `wxTerminal` is created with `wxWANTS_CHARS`, so Tab and Ctrl+Tab reach bash instead of moving the focus.

## Closing

```mermaid
sequenceDiagram
    participant T as wxTerminal
    participant P as Pane
    participant C as Pages (Books / SinglePage)
    participant F as wxFrame
    participant A as MyTerminalApp
    T->>T: shell exits, onShellExit, requestClose()
    T-)P: EVT_TERMINAL_CLOSE_REQUEST (posted)
    P->>P: erase from terminals, Destroy() the terminal
    opt no terminal left
        P-)C: EVT_PAGE_CLOSE_REQUEST (posted)
        C->>C: detachPage (RemovePage / Detach), Hide
        C->>F: EVT_PAGE_REMOVED (pane)
        F->>A: propagates to the app
        A->>A: erase from the window's panes, Destroy() the pane
        opt last page
            C->>A: EVT_PAGES_EMPTY (container)
            A->>F: Close(true)
            F->>A: wxEVT_CLOSE_WINDOW, closeWindow
            A->>A: erase from windows, Destroy() the frame (deferred)
        end
    end
```

- **The shell exits.** `onShellExit` deletes the fd source, closes the shell, and posts `EVT_TERMINAL_CLOSE_REQUEST` (`requestClose`). The same happens if `spawn` fails in the constructor. The pane destroys the terminal; a `SinglePane` is then empty and asks to be closed.
- **⌘W** (Close, `ID_CLOSE_PANE`) calls `pages.current()->closeActive()`, which posts `EVT_TERMINAL_CLOSE_REQUEST` for the pane's active terminal, exactly as if its shell had exited. In a `MultiPane` the other panes take its space; the tab closes with its last terminal. A `SinglePane` closes at once. `closeCurrent()` is no longer bound to a key.
- **The tab's ×.** AUI sends `wxEVT_AUINOTEBOOK_PAGE_CLOSE`; `Books::onTabClose` vetoes it and posts the request (`Pages::requestClose`).
- **The last page goes.** The container sends `EVT_PAGES_EMPTY`. `onPagesEmpty` finds the `AppWindow` whose container sent it and closes its frame.
- **Closing a frame** (its close button, `Close`, or Quit, which closes every frame) calls `closeWindow` from the frame's `wxEVT_CLOSE_WINDOW`:
  1. `closeAll()` removes every page, so the app destroys every pane of that window, and with them their terminals; its `panes` ends empty. No `EVT_PAGES_EMPTY` is sent, because the frame is already closing.
  2. The `AppWindow` is erased, and its frame's deleter calls `Destroy()`. `closeAll()` must come first: destroying a pane still in a `wxAuiNotebook` would leave the notebook holding a deleted page. For a top-level window that deletion is deferred until the event loop is idle, so it is safe inside the frame's own handler.
  3. The handler does not call `Skip()`, so wx does not destroy the frame a second time.

  When the last frame is gone, wx ends the main loop.
- **A shell's teardown.** Destroying a `wxTerminal` deletes its fd source, then `Shell::~Shell` sends `SIGKILL` and reaps the child (see [data-flow.md](../data-flow.md#shell-exit-and-shutdown)), so closing a tab or window leaves no `bash` behind.
