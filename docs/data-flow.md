# Data flow traces

[← Architecture](../ARCHITECTURE.md)

## Startup

```
wxIMPLEMENT_APP(MyTerminalApp)             src/Main.cpp
  └─ MyTerminalApp::OnInit()                src/MyTerminalApp.cpp
       ├─ argv: --single → single_page
       ├─ Bind(EVT_PAGE_REMOVED, EVT_PAGES_EMPTY, New Window, Quit)
       └─ newWindow(): new wxFrame (600×400), makePages(frame) (Books<Pane>, or SinglePage<Pane>) in a sizer, menu bar, bindMenu, Show
            └─ newPane(pages): pages.addPage<SinglePane>("bash"), stored in that window's panes
                 └─ new SinglePane(pages)                         src/widgets/panes/SinglePane.h
                      └─ new wxTerminal(pane, …, settings = Setting{}), stored in the pane's terminals   src/widgets/terminal/wxTerminal.cpp
                      ├─ wxBG_STYLE_PAINT
                      ├─ setColors(settings): default_foreground / default_background from settings (white on black)
                      ├─ setFont(settings): settings.fonts size and face (default 15 pt teletype); regular, bold, italic and bold-italic fonts
                      │    → font_width, font_height in pixels
                      │    → fitGridToWindow(): rows = max(1, window_height / font_height), cols likewise;
                      │      terminal.resize(rows, cols)
                      ├─ shell.spawn("/bin/bash", {"bash"})  src/widgets/terminal/core/shell/Shell.cpp
                      │    forkpty(); the child sets TERM=xterm-256color (TERM_TYPE) and calls execvp; the master fd is made non-blocking
                      ├─ AddSourceForFD(shell.fd(), this, INPUT | EXCEPTION)
                      ├─ shell.setWindowSize(rows, cols): ioctl(TIOCSWINSZ) so the shell knows rows × cols
                      ├─ Bind(wxEVT_PAINT → render)
                      ├─ Bind(wxEVT_CHAR  → processKeyPress)
                      └─ Bind(wxEVT_SIZE  → onResize)
```

The frame puts the container in a vertical `wxBoxSizer` with `wxEXPAND`, the container gives its page the whole area (`Books` through the notebook, `SinglePage` through its own sizer), and the pane gives its terminal the whole pane through the pane's sizer, so the terminal fills the frame and receives size events. See [feats/tabs.md](feats/tabs.md).

## Output path: from the shell to the screen

```mermaid
flowchart LR
    SH[bash, on the pty slave] -->|bytes| PM[Shell: pty master fd]
    PM -->|fd becomes readable| EL[wx event loop / CFRunLoop + kqueue]
    EL --> RW[wxTerminal::OnReadWaiting]
    RW -->|"read() until EAGAIN"| FEED[Terminal::feed]
    FEED --> TOK[PtyParser::parse]
    TOK -->|"vector&lt;PtyData&gt;, appended"| Q[(deque&lt;PtyData&gt; raw_data)]
    Q --> FMT[RenderGrid::formatRawData]
    FMT --> DISP[RenderGrid::applyToken]
    DISP -->|PRINTABLE / BS / TAB / CR / LF| G[active Screen: LineBuffer or Grid]
    DISP -->|ANSI| ANSI[applyAnsi → ParsedAnsi → Screen methods]
    ANSI --> G
    FMT -->|"takeReplies(), returned by feed"| REP["shell.write (replies to requests)"]
    FMT --> UPD["Viewport::update"]
    UPD --> RF["Refresh()"]
    RF --> PAINT[wxTerminal::render]
    PAINT -->|"terminal.cellAt for each visible cell"| VP[Viewport]
    VP --> G
```

1. **Wake** (`wxTerminal::OnReadWaiting`). The fd from `shell.fd()` is registered with the wx event loop. On macOS that is a `CFFileDescriptor` on the main CFRunLoop, backed by kqueue. The main thread sleeps until the shell writes something, and then wx calls `OnReadWaiting` on the main thread. Nothing runs while the terminal is idle.
2. **Read** (`Shell::read`). `OnReadWaiting` calls `shell.read(bytes)`. The fd is non-blocking, so `Shell::read` keeps reading until `read()` returns `EAGAIN`, and one wake-up drains everything that is available. Each pass asks the pty how many bytes are waiting (`ioctl(FIONREAD)`), resizes its `read_buffer` member (a `std::vector<char>`) to that size, with `MIN_READ_SIZE` (4096) as the minimum, then reads into it and appends the bytes actually read to `bytes`. Once the shell side has closed (EOF or `EIO`), `shell.exited()` becomes true. `resize` keeps the allocated memory, so the vector grows to the largest burst seen and is reused after that. There is no fixed limit.
3. **Tokenize** (`Terminal::feed`). `OnReadWaiting` hands the bytes to `terminal.feed(bytes)`, the wx-free facade over the model (`src/widgets/terminal/core/layers/Terminal.cpp`). `feed` calls `parser.parse(bytes)`: `PtyParser` turns the bytes of one read into a `std::vector<PtyData>` of complete tokens, which `feed` appends to `raw_data`. The tokenizer state is private to `Terminal`'s `PtyParser` member, so an escape sequence split across two reads is still recognized. See [ansi-handling.md](ansi-handling.md).
4. **Apply** (`RenderGrid::formatRawData`, called by `feed`). This drains the queue in order. `applyToken` sends `ANSI` tokens to `applyAnsi` (see [ansi-handling.md](ansi-handling.md)), because a private mode may switch screens. Every other type is looked up in `TOKEN_HANDLERS` (`include/widgets/terminal/core/layers/Handlers.h`), a table of pointers to `Screen` member functions, and the handler is called on the active screen (see [screen-model.md](screen-model.md)):
   - `PRINTABLE` → `onPrintable` → `putChar` (or `combineChar` for a combining mark): writes the character, one or two columns wide, and advances the cursor (see [feats/unicode.md](feats/unicode.md)). On the main screen the logical line just gets longer; wrapping is worked out when the screen is laid out.
   - `BACKSPACE` → `onBackspace` → `backspace`: moves one column left.
   - `TAB` → `onTab`: moves to the next multiple of 8 columns with `moveCursor`.
   - `CARRIAGE` → `onCarriageReturn` → `carriageReturn`: moves to the start of the visual row.
   - `NEWLINE` → `onNewline` → `lineFeed`: moves down one visual row, appending a line at the bottom when needed, which scrolls the screen.
   - `ESCAPE` → `onEscape`: `ESC 7`/`ESC 8` save and restore the cursor (and, in `RenderGrid::saveOrRestorePen` just before, the pen), `ESC D` → `lineFeed`, `ESC E` → `carriageReturn` + `lineFeed`, `ESC M` → `reverseIndex` (up one row, or scroll down on the top row); other escape sequences are ignored. See [ansi-handling.md](ansi-handling.md).
   - `BELL` has no entry in the table, so it is ignored.
   - `ANSI` tokens with final byte `m` (SGR) update `RenderGrid`'s `Pen` (`Pen::selectGraphicRendition`) instead of going to a `Screen` handler; see [feats/colors.md](feats/colors.md).
   - Requests (`CSI 6 n`, `CSI c`, `CSI > c`, …) append a reply to `RenderGrid::replies`.

   **View and replies:** after `formatRawData`, `feed` calls `Viewport::update` (which returns the view to the bottom when needed; see [feats/scroll.md](feats/scroll.md)) and returns the queued replies from `RenderGrid::takeReplies()`. `OnReadWaiting` writes them to the shell (`shell.write(terminal.feed(bytes))`), so a program that asked for the cursor position or the terminal type gets its answer as input. See [feats/vim.md](feats/vim.md).
5. **Paint** (`wxTerminal::render`). After the whole batch is applied, `OnReadWaiting` calls `Refresh()` once, which queues a paint event. `render` fills the update region (`GetUpdateRegion().GetBox()`) with the default background, then walks the rows that region covers and every column, and for each position calls `terminal.cellAt(row, col)`, which goes to `Viewport::cellAt` and reads the active screen or, while the main screen is scrolled back, the rows of the view (see [feats/scroll.md](feats/scroll.md)); null means an empty cell with the default style. Otherwise it resolves the cell's colours, fills the background if it is not the default (or the cell is inverse), skips the right half of a wide character, draws the character and its combining marks (`wxTerminal::glyph`) with the font for its bold/italic flags at `(col × font_width, row × font_height)` unless it is empty, a plain space or hidden (the font, text colour and brush are set only when they change from the previous cell), and draws underline and strikethrough lines (see [feats/colors.md](feats/colors.md)). Finally it draws a filled rectangle at the cursor if `terminal.cursor(row, col)` returns true. It returns false when the program has hidden the cursor (`CSI ?25 l`, `RenderGrid::cursorVisible()`) or the cursor is outside the view (while the main screen is scrolled away from it).

## Input path: from the keyboard to the shell

`wxTerminal::processKeyPress` (`wxEVT_CHAR`) first offers the key to its pane as `EVT_TERMINAL_KEY`, a copy of the event that propagates up the window chain. A `MultiPane` may take it (synced input, see [feats/panes.md](feats/panes.md)); a `SinglePane` lets it through. If nothing handles it, `wxTerminal::type` works out the character, or which arrow was pressed, and asks `Terminal` for the bytes: `terminal.typeText(c)` (the character as UTF-8) or `terminal.typeArrow(Arrow::UP …)` (`enum class Arrow` in `include/widgets/terminal/core/values/Keys.h`). Both return the view to the bottom (`Viewport::scrollToBottom`), so typing while scrolled back returns to the live screen. `type` passes the bytes to `shell.write`; a key that produces none writes nothing. The widget never draws typed characters itself. They appear only when the shell echoes them back through the output path, as in a real terminal.

| Key | Bytes sent |
|---|---|
| Printable Unicode (≥ 32) | the character, UTF-8 encoded (`Utf8Codec::encode`) |
| Control characters (< 32): Ctrl-letter as macOS delivers it, Tab, Return, Esc, Backspace | sent unchanged, for example Ctrl-C → 0x03, which the pty's line discipline turns into `SIGINT` for the foreground job |
| Raw Ctrl (`wxMOD_RAW_CONTROL`) + a key from `@` to `~`, if wx reports the key itself | `key & CONTROL_MASK` (0x1F), so `c` and `C` both give 0x03 and `[` gives Esc |
| Arrow keys | `ESC [ A/B/C/D` (`ARROW_UP`, `ARROW_DOWN`, `ARROW_RIGHT`, `ARROW_LEFT`: `constexpr std::string_view` constants in `include/widgets/terminal/core/values/Keys.h`). While the program has turned on application cursor keys (`CSI ?1 h`, `RenderGrid::appCursorKeys()`), `ESC O A/B/C/D` instead (`APP_ARROW_UP` and so on). Chosen by `Terminal::arrowBytes` |

## Scroll path

`wxTerminal::onMouseWheel` (`wxEVT_MOUSEWHEEL`) turns the wheel rotation into rows and calls `terminal.wheel(rows, pointer)`, then writes what it returns and calls `Refresh()`. If the program has turned on mouse reporting, `wheel` returns one wheel report per row (see the mouse path below). Otherwise, on the main screen it calls `Viewport::scroll(rows)`, which moves the view's anchor through the history, and returns nothing to send. On the alternate screen it writes one Up or Down arrow per row to the shell instead, in the same form as a typed arrow key. The full trace is in [feats/scroll.md](feats/scroll.md).

## Mouse and focus path

Mouse buttons (`wxEVT_LEFT_DOWN` … `wxEVT_RIGHT_UP`, `onMouseButton`) and motion (`wxEVT_MOTION`, `onMouseMotion`) are sent to the shell only while the program has asked for mouse reporting (`CSI ?1000`/`?1002`/`?1003 h`, `Terminal::mouseReporting()`). `wxTerminal::pointerAt` turns the event into a `MousePointer` (cell and modifiers, `include/widgets/terminal/core/values/Mouse.h`), and `Terminal::mouseButton` or `Terminal::mouseMotion` returns the report: `Terminal::mouseReport` encodes the button, the modifiers and the cell as `ESC [ < b ; x ; y M`/`m` (SGR, `CSI ?1006 h`) or as `ESC [ M` and three bytes. Focus changes (`wxEVT_SET_FOCUS`, `wxEVT_KILL_FOCUS`, `onFocus`) write what `Terminal::focus` returns: `ESC [ I` / `ESC [ O` while focus reporting is on (`CSI ?1004 h`), nothing otherwise. The full trace is in [feats/vim.md](feats/vim.md).

## Resize path

`wxTerminal::onResize` (`wxEVT_SIZE`) calls `fitGridToWindow()` and then `event.Skip()`. `fitGridToWindow` works out the new rows and columns from the window size and the font size, each at least 1. macOS sends many size events while the window is being dragged, so it calls `terminal.resize(rows, cols)`, which returns false and does nothing if the number of rows and columns has not changed. Otherwise:

1. `Terminal::resize` calls `RenderGrid::resize`. On the main screen this only stores the new size, and the next layout reflows the text. On the alternate screen it pads or truncates the grid and clamps the cursor. Then `Viewport::update` clamps the anchor to the new wrapping if the user has scrolled back (see [feats/scroll.md](feats/scroll.md)).
2. `fitGridToWindow` calls `shell.setWindowSize(rows, cols)`, which uses `ioctl(TIOCSWINSZ)` to tell the shell; the kernel then sends `SIGWINCH` to the shell, and the shell redraws;
3. and `Refresh()`.

`setFont(settings)` goes through the same `fitGridToWindow` path, so changing the font at runtime resizes the grid and notifies the shell exactly like a window resize. `setColors(settings)` only changes the default colours and repaints.

## Shell exit and shutdown

- **The shell exits** (for example the user types `exit`). On macOS, `read()` on the master side then returns `0` or fails with `EIO`, so `shell.read` marks the shell as exited and `OnReadWaiting`, seeing `shell.exited()`, schedules `onShellExit`. `OnExceptionWaiting` just calls `OnReadWaiting`, so an exception on the fd goes through the same read and the same single exit path; a spurious exception drains nothing and changes nothing. Later wake-ups return early because `shell.exited()` is already true, so `onShellExit` is scheduled once. `onShellExit` is scheduled with `CallAfter`, so the event source is never deleted from inside its own callback. `onShellExit` then:
  1. deletes the event source;
  2. calls `shell.close()`, which sends `SIGKILL` (harmless if the shell is already gone), reaps it with `waitpid` so no zombie is left, and closes the pty fd. `SIGKILL` cannot be caught or ignored, so the blocking `waitpid` always returns; with `SIGHUP`, a shell that ignores it (`trap '' HUP`) would hang the UI thread. The cost is that bash gets no chance to clean up: it does not save its history or pass `SIGHUP` on to its background jobs, which keep running. The foreground job still gets `SIGHUP` from the kernel when the pty is closed;
  3. posts `EVT_TERMINAL_CLOSE_REQUEST` (`requestClose`, with `wxPostEvent`). The terminal's pane destroys it; a pane left with no terminal posts `EVT_PAGE_CLOSE_REQUEST`, the container removes the pane and the app destroys it; if it was the last page, the frame closes, and closing the last frame ends the app. See [feats/tabs.md](feats/tabs.md).
- **The tab or window is closed** while the shell is still running. The app destroys the pane, and the pane its terminals. `wxTerminal::~wxTerminal` deletes the event source. The `shell` member is destroyed after that, and `Shell::~Shell` calls `close()`, so the fd source is always removed before the fd is closed. `close()` is idempotent, so it is safe after `onShellExit` too.
