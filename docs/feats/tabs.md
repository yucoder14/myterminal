# Tabs and windows

[← Architecture](../../ARCHITECTURE.md)

The app can open several windows, each holding one or more terminals. Who does what:

| Piece | File | Job |
|---|---|---|
| `MyTerminalApp<Container>` | `include/MyTerminalApp.h`, `src/MyTerminalApp.cpp` | Creates the frames and their menu bars. Owns every frame in `windows`, one `AppWindow` per frame. Each `AppWindow` holds its frame, its container and the terminals shown in that frame (`terminals`). The app destroys them all. |
| `Pages<Page>` | `include/widgets/pages/Pages.h`, `src/widgets/pages/Pages.cpp` | Abstract base of both containers. It creates pages, posts and handles close requests, and sends the removal events. It keeps no list of pages. |
| `Books<Page>` | `include/widgets/pages/Books.h`, `src/widgets/pages/Books.cpp` | Tabbed container: a `wxAuiNotebook` and a `Pages`. Its style is `TAB_STYLE`: tabs on top, reordering by drag, and a × on the active tab. AUI's default also splits the notebook into panes when a tab is dragged to an edge, closes a tab on middle-click and shows scroll buttons when the tabs overflow; those flags are left out. AUI still scrolls the tab bar to keep the selected tab visible. |
| `SinglePage<Page>` | `include/widgets/pages/SinglePage.h`, `src/widgets/pages/SinglePage.cpp` | One-page container: a `wxPanel` with a sizer and a `Pages`. It is the old single-terminal window, kept for testing. |
| `wxTerminal` | `src/widgets/terminal/wxTerminal.cpp` | A page. When its shell exits, it asks to be closed. |
| Events | `include/widgets/Events.h` | `EVT_PAGE_CLOSE_REQUEST`, `EVT_PAGE_REMOVED`, `EVT_PAGES_EMPTY` |
| Menu ids | `include/Menu.h` | `ID_NEW_TAB`, `ID_NEW_WINDOW`, `ID_CLOSE_TAB`, `ID_NEXT_TAB`, `ID_PREV_TAB`, `ID_SELECT_TAB_FIRST` … `+8` |

The hierarchy is `MyTerminalApp` → `wxFrame` → container → `wxTerminal`. The build chooses the container: with `MYTERMINAL_TABS` on (the default), `src/Main.cpp` implements `MyTerminalApp<Books<wxTerminal>>`. With `cmake -B build -DMYTERMINAL_TABS=OFF` it implements `MyTerminalApp<SinglePage<wxTerminal>>`.

## The container contract

A container derives from a wx window and from `Pages<Page>`, and passes itself to `Pages` as that window: `class Books : public wxAuiNotebook, public Pages<Page>`. `Pages` cannot itself be a `wxWindow`, because each container already has one and wx does not support virtual inheritance of `wxWindow`. So it holds the container's window as `self` and binds `EVT_PAGE_CLOSE_REQUEST` on it (wx allows a handler that is not a `wxEvtHandler`; `~Pages` unbinds it). As class templates, their `.cpp` files are included by their headers (see [conventions.md](../conventions.md#files)).

What `MyTerminalApp` calls, all on `Pages` except the constructor and `MULTIPLE_PAGES`:

```cpp
explicit Container(wxWindow *parent);
static constexpr bool MULTIPLE_PAGES;   // Books: true, SinglePage: false; read with if constexpr
template <typename... Args>
std::unique_ptr<Page> addPage(const wxString &title, Args &&...args);   // make_unique<Page>(&self, args...), insertPage, SetFocus
void closeCurrent();                    // post a close request for currentPage()
void closeAll();                        // remove currentPage() until there is none, without EVT_PAGES_EMPTY
virtual void selectNext(); virtual void selectPrevious(); virtual void select(std::size_t index);   // no-ops unless overridden (Books)
```

What a container implements (protected, pure virtual in `Pages`):

| Virtual | `Books` | `SinglePage` |
|---|---|---|
| `insertPage(Page &, title)` | `AddPage(&page, title, true)` | removes the old page if any, adds the new one to the sizer, `Layout()` |
| `detachPage(wxWindow &) → bool` | `GetPageIndex`; if found, `RemovePage` | if it is the page, `Detach` it from the sizer |
| `currentPage() → wxWindow *` | `GetCurrentPage()` | the page, or null |

`addPage` is a member template, so it cannot be virtual; it calls the virtual `insertPage` instead.

`Pages::onCloseRequest` handles `EVT_PAGE_CLOSE_REQUEST` (whose event object is the page) with `removePage(page, true)`:
1. `detachPage` removes the page; if the container does not hold it, nothing else happens.
2. The page is hidden, and `EVT_PAGE_REMOVED` is sent with the page as the event object.
3. If `currentPage()` is now null, `EVT_PAGES_EMPTY` is sent with the container as the event object.

## Ownership: removal never destroys

wx deletes a window's children along with it, but the terminals belong to the app. Two rules keep both true:

1. **A container never destroys a page.** `Books::detachPage` uses `RemovePage`, not `DeletePage`, and `SinglePage::detachPage` detaches the page from its sizer. The page is hidden but is still a child of the container. `Pages::removePage` then sends `EVT_PAGE_REMOVED` *synchronously* (`ProcessWindowEvent`). The app finds the page's window by its parent (the page is still a child of its container, and `findWindow` matches the container), erases the page from that window's `terminals`, and that `std::unique_ptr`'s `WindowDestroyer` calls `Destroy()`. `Destroy()` deletes a child window at once, so the page is gone before anything else can delete it.
2. **Every close takes that path.** The shell exiting, ⌘W, the tab's × and closing a frame all end in the container's removal. So no `terminals` list ever holds a window that wx has already deleted, and when the last frame closes both containers are empty.

The events need no back-pointers. A `wxCommandEvent` that a window does not handle goes to its parent, and from the top-level frame on to `wxTheApp`. So `EVT_PAGE_REMOVED` sent by the container goes through the frame and reaches the app's handler, which `OnInit` binds once.

Two requests are *posted* (`wxPostEvent`, which copies the event into the handler's queue) instead of handled at once:
- `wxTerminal` posts its close request, so it is never destroyed inside one of its own methods.
- AUI's × is vetoed (`onTabClose`) and turned into a posted request, so no page is removed while AUI is still handling its own event.

A posted request whose page is already gone is not found by `detachPage` and does nothing.

## Opening

- **Startup.** `OnInit` binds `EVT_PAGE_REMOVED`, `EVT_PAGES_EMPTY`, New Window and Quit on the app, then calls `newWindow()`.
- **`newWindow()`**:
  1. creates a 600×400 `wxFrame` and a `Container(frame)` in a `wxBoxSizer`, with a new menu bar (`makeMenuBar`);
  2. stores `AppWindow{frame, pages, terminals}` with an empty `terminals`;
  3. binds the frame's menu ids and its `wxEVT_CLOSE_WINDOW` (`bindMenu`);
  4. shows the frame and calls `newTerminal`.
- **`newTerminal(pages)`.** It calls `pages.addPage("bash", wxID_ANY, wxDefaultPosition, wxDefaultSize)`. The container creates the `wxTerminal` with `std::make_unique` as its own child, adds it, selects it and focuses it, and returns the `std::unique_ptr`. The app finds the `AppWindow` for `pages` and moves it straight into that window's `terminals`, so ownership is never held by a raw pointer. The `std::unique_ptr<wxTerminal>` converts to `std::unique_ptr<wxTerminal, WindowDestroyer>` because `WindowDestroyer` can be built from a `std::default_delete`.
- **New Tab (⌘T)** goes to `newTab`. When `Container::MULTIPLE_PAGES` is true (`if constexpr`), it adds a terminal to that frame's container; with `SinglePage` it opens a new window.
- **New Window (⌘N)** calls `newWindow()`.

## Switching

| Menu item | Shortcut | Call |
|---|---|---|
| Next Tab | ⌘} (⌘⇧]) | `selectNext()` (`AdvanceSelection(true)`, wraps around) |
| Previous Tab | ⌘{ (⌘⇧[) | `selectPrevious()` |
| Tab 1–9 | ⌘1–⌘9 | `select(i)`, ignored past the last tab |

`Books::onPageChanged` focuses the newly selected page, so typing goes to it. Background terminals keep reading their shells, because each one registers its own fd with the event loop. They are only not painted until they are shown.

In a wx accelerator, `Ctrl` means Cmd on macOS. Menu accelerators are handled before the focused window sees the key, so ⌘ shortcuts never reach `wxTerminal::processKeyPress`, while the physical Control key still goes to the shell. The next and previous shortcuts are written with the shifted characters `}` and `{`, which is how Cocoa matches ⌘⇧] and ⌘⇧[. `wxTerminal` is created with `wxWANTS_CHARS`, so Tab and Ctrl+Tab reach bash instead of moving the focus.

## Closing

```mermaid
sequenceDiagram
    participant T as wxTerminal
    participant C as Pages (Books / SinglePage)
    participant F as wxFrame
    participant A as MyTerminalApp
    T->>T: shell exits, onShellExit, requestClose()
    T-)C: EVT_PAGE_CLOSE_REQUEST (posted)
    C->>C: detachPage (RemovePage / Detach), Hide
    C->>F: EVT_PAGE_REMOVED (page)
    F->>A: propagates to the app
    A->>A: erase from the window's terminals, Destroy() the page
    opt last page
        C->>A: EVT_PAGES_EMPTY (container)
        A->>F: Close(true)
        F->>A: wxEVT_CLOSE_WINDOW, closeWindow
        A->>A: erase from windows, Destroy() the frame (deferred)
    end
```

- **The shell exits.** `onShellExit` deletes the fd source, closes the shell, and posts `EVT_PAGE_CLOSE_REQUEST` (`requestClose`). The same happens if `spawn` fails in the constructor.
- **⌘W** calls `closeCurrent()`, which posts the same request for the current page.
- **The tab's ×.** AUI sends `wxEVT_AUINOTEBOOK_PAGE_CLOSE`; `Books::onTabClose` vetoes it and posts the request (`Pages::requestClose`).
- **The last page goes.** The container sends `EVT_PAGES_EMPTY`. `onPagesEmpty` finds the `AppWindow` whose `pages` sent it and closes its frame.
- **Closing a frame** (its close button, `Close`, or Quit, which closes every frame) calls `closeWindow` from the frame's `wxEVT_CLOSE_WINDOW`:
  1. `closeAll()` removes every page, so the app destroys every terminal of that window and its `terminals` ends empty. No `EVT_PAGES_EMPTY` is sent, because the frame is already closing.
  2. The `AppWindow` is erased, and its frame's deleter calls `Destroy()`. `closeAll()` must come first: destroying a terminal still in a `wxAuiNotebook` would leave the notebook holding a deleted page. For a top-level window that deletion is deferred until the event loop is idle, so it is safe inside the frame's own handler.
  3. The handler does not call `Skip()`, so wx does not destroy the frame a second time.

  When the last frame is gone, wx ends the main loop.
- **A shell's teardown.** Destroying a `wxTerminal` deletes its fd source, then `Shell::~Shell` sends `SIGKILL` and reaps the child (see [data-flow.md](../data-flow.md#shell-exit-and-shutdown)), so closing a tab or window leaves no `bash` behind.
