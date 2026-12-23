# Data flow traces

[← Architecture](../ARCHITECTURE.md)

## Startup

```
IMPLEMENT_APP(MyApp)                       src/MyApp.cpp
  └─ MyApp::OnInit()
       └─ new MyFrame("Test")              src/MyFrame.cpp (600×400 wxFrame)
            └─ new Terminal(this, …)       src/Terminal.cpp
                 ├─ black background, wxBG_STYLE_PAINT
                 ├─ font: 15 pt teletype → font_width, font_height in pixels
                 ├─ rows = window_height / font_height, cols = window_width / font_width
                 ├─ grid.resizeRenderGrid(rows, cols)
                 ├─ spawnShell("/bin/bash", {"bash"}): forkpty(); the child calls execvp
                 ├─ Bind(wxEVT_PAINT → render)
                 ├─ Bind(wxEVT_CHAR  → processKeyPress)
                 ├─ make pty_master non-blocking (fcntl O_NONBLOCK)
                 ├─ AddSourceForFD(pty_master, this, INPUT | EXCEPTION)
                 ├─ Bind(wxEVT_PAINT → render)
                 ├─ Bind(wxEVT_CHAR  → processKeyPress)
                 └─ Bind(wxEVT_SIZE  → onResize)
```

`MyFrame` puts the `Terminal` in a vertical `wxBoxSizer` with `wxEXPAND`, so the widget fills the frame and receives size events.

## Output path: from the shell to the screen

```mermaid
flowchart LR
    SH[bash, on the pty slave] -->|bytes| PM[pty_master fd]
    PM -->|fd becomes readable| EL[wx event loop / CFRunLoop + kqueue]
    EL --> RW[Terminal::OnReadWaiting]
    RW -->|"read() until EAGAIN"| TB[Terminal::tokenizeBytes]
    TB -->|each byte| TOK[getPtyData tokenizer]
    TOK -->|complete PtyData| Q[(deque&lt;PtyData&gt; raw_data)]
    Q --> FMT[RenderGrid::formatRawData]
    FMT --> DISP[RenderGrid::setRenderGridElement]
    DISP -->|PRINTABLE / BS / TAB / CR / LF| G[active Grid]
    DISP -->|ANSI| ANSI[setAnsi → parseAnsiString → handlers]
    ANSI --> G
    FMT --> RF["Refresh()"]
    RF --> PAINT[Terminal::render]
    PAINT -->|getRenderGridElement for each visible cell| G
```

1. **Wake** (`Terminal::OnReadWaiting`). `pty_master` is registered with the wx event loop. On macOS that is a `CFFileDescriptor` on the main CFRunLoop, backed by kqueue. The main thread sleeps until the shell writes something, and then wx calls `OnReadWaiting` on the main thread. Nothing runs while the terminal is idle.
2. **Read**. The fd is non-blocking, so `OnReadWaiting` keeps reading until `read()` returns `EAGAIN`, and one wake-up drains everything that is available. Each pass asks the pty how many bytes are waiting (`ioctl(FIONREAD)`), resizes the `read_buffer` member (a `std::vector<char>`) to that size, with `MIN_READ_SIZE` (4096) as the minimum, then reads into it and shrinks it to the number of bytes actually read. `resize` keeps the allocated memory, so the vector grows to the largest burst seen and is reused after that. There is no fixed limit.
3. **Tokenize** (`Terminal::tokenizeBytes` → `getPtyData`). Each byte is turned into a `PtyData` token, and complete tokens are pushed onto `raw_data`. The tokenizer state is kept in `Terminal` members, so an escape sequence split across two reads is still recognized. See [ansi-handling.md](ansi-handling.md).
4. **Apply** (`RenderGrid::formatRawData`). This drains the queue in order. `setRenderGridElement` dispatches each token on its `type`:
   - `PRINTABLE` → `setPrintable`: write the cell and advance the caret. At the right edge it wraps: it calls `setNewline` and sets `line_break` on the cell, marking a soft wrap.
   - `BACKSPACE` → `setBackspace`: move the caret left.
   - `TAB` → `setTab`: move 4 columns right.
   - `CARRIAGE` → `setCarriage`: move to column 0.
   - `NEWLINE` → `setNewline`: move down one row. When the caret passes the last row, a row is appended and the screen scrolls. See [screen-model.md](screen-model.md).
   - `ANSI` → `setAnsi`. See [ansi-handling.md](ansi-handling.md).
   - `BELL` and `ESCAPE` are recognized and ignored.
5. **Paint** (`Terminal::render`). After the whole batch is applied, `OnReadWaiting` calls `Refresh()` once, which queues a paint event. `render` clears the device context and walks the visible rows and columns. For each cell it calls `getRenderGridElement(i, j)`, which adds `row_top`, and draws the character with `DrawText` at `(col × font_width, row × font_height)`. Cells marked as soft wraps are drawn in red as a debugging aid. Finally it draws a filled rectangle at the render caret to show the cursor.

## Input path: from the keyboard to the shell

`Terminal::processKeyPress` (`wxEVT_CHAR`) builds the bytes for each key event in a `std::string` and `write()`s them to `pty_master`. If a key produces no bytes, nothing is written. The widget never draws typed characters itself. They appear only when the shell echoes them back through the output path, as in a real terminal.

| Key | Bytes sent |
|---|---|
| Printable Unicode (≥ 32) | the character |
| Ctrl + key (`wxMOD_RAW_CONTROL`) | `key − 64`, for example Ctrl-C → 0x03 |
| Tab, Return | 0x09, 0x0D |
| Arrow keys | `ESC [ A/B/C/D` (`ARROW_UP`, `ARROW_DOWN`, `ARROW_RIGHT`, `ARROW_LEFT`: `constexpr std::string_view` constants in `include/Constants.h`) |

## Resize path

`Terminal::onResize` (`wxEVT_SIZE`) works out the new rows and columns from the window size and the font size. It calls `grid.resizeRenderGrid` and tells the shell the new size with `ioctl(pty_master, TIOCSWINSZ)`, which makes the kernel send `SIGWINCH` to the shell.

## Shell exit and shutdown

- **The shell exits** (for example the user types `exit`). On macOS, `read()` on the master side then returns `0` or fails with `EIO`, and `OnReadWaiting` sets `shell_exited`. `OnExceptionWaiting` does the same if the event loop reports an exception on the fd. `onShellExit` is scheduled with `CallAfter`, so the event source is never deleted from inside its own callback. `onShellExit` then:
  1. deletes the event source;
  2. reaps the shell with `waitpid`, so no zombie process is left;
  3. closes `pty_master`;
  4. closes the frame, which ends the app.
- **The window is closed** while the shell is still running. `Terminal::~Terminal` deletes the event source before the handler goes away, sends `SIGHUP` to the shell, reaps it and closes the fd.
