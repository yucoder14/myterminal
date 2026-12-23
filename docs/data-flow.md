# Data flow traces

[← Architecture](../ARCHITECTURE.md)

## Startup

```
IMPLEMENT_APP(MyApp)                       src/main.cpp
  └─ MyApp::OnInit()
       └─ new MyFrame("Test")              src/frame.cpp   (600×400 wxFrame)
            └─ new Terminal(this, …)       src/terminal.cpp
                 ├─ black background, wxBG_STYLE_PAINT
                 ├─ font: 15 pt teletype → font_width, font_height in pixels
                 ├─ rows = window_height / font_height, cols = window_width / font_width
                 ├─ grid.resizeRenderGrid(rows, cols)
                 ├─ spawnShell(): forkpty(); the child calls execvp("/bin/bash")
                 ├─ Bind(wxEVT_PAINT → render)
                 ├─ Bind(wxEVT_CHAR  → processKeyPress)
                 ├─ Bind(wxEVT_SIZE  → onResize)
                 └─ wxTimer(1 ms), Bind(wxEVT_TIMER → onTimer)
```

`MyFrame` puts the `Terminal` in a vertical `wxBoxSizer` with `wxEXPAND`, so the widget fills the frame and receives size events.

## Output path: from the shell to the screen

```mermaid
flowchart LR
    SH[bash, on the pty slave] -->|bytes| PM[pty_master fd]
    T[wxTimer, every 1 ms] --> TM[Terminal::onTimer]
    TM -->|"waitpid(WNOHANG): shell still alive?"| SEL["select(pty_master, timeout 0)"]
    SEL -->|readable| RD[Terminal::readFromPty]
    PM --> RD
    RD -->|each byte| TOK[getPtyData tokenizer]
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

1. **Poll** (`Terminal::onTimer`). Every timer tick runs `waitpid(shell_pid, WNOHANG)`. If the shell has exited, the timer stops. Otherwise a zero-timeout `select()` checks whether `pty_master` has bytes waiting.
2. **Read** (`Terminal::readFromPty`). Up to 64 KiB is read into the `buf` member.
3. **Tokenize** (`getPtyData`). Each byte is turned into a `PtyData` token, and complete tokens are pushed onto `raw_data`. See [ansi-handling.md](ansi-handling.md).
4. **Apply** (`RenderGrid::formatRawData`). This drains the queue in order. `setRenderGridElement` dispatches each token on its `type`:
   - `PRINTABLE` → `setPrintable`: write the cell and advance the caret. At the right edge it wraps: it calls `setNewline` and sets `line_break` on the cell, marking a soft wrap.
   - `BACKSPACE` → `setBackspace`: move the caret left.
   - `TAB` → `setTab`: move 4 columns right.
   - `CARRIAGE` → `setCarriage`: move to column 0.
   - `NEWLINE` → `setNewline`: move down one row. When the caret passes the last row, a row is appended and the screen scrolls. See [screen-model.md](screen-model.md).
   - `ANSI` → `setAnsi`. See [ansi-handling.md](ansi-handling.md).
   - `BELL` and `ESCAPE` are recognized and ignored.
5. **Paint** (`Terminal::render`). `Refresh()` queues a paint event. `render` clears the device context and walks the visible rows and columns. For each cell it calls `getRenderGridElement(i, j)`, which adds `row_top`, and draws the character with `DrawText` at `(col × font_width, row × font_height)`. Cells marked as soft wraps are drawn in red as a debugging aid. Finally it draws a filled rectangle at the render caret to show the cursor.

## Input path: from the keyboard to the shell

`Terminal::processKeyPress` (`wxEVT_CHAR`) translates each key event into bytes and `write()`s them to `pty_master`. The widget never draws typed characters itself. They appear only when the shell echoes them back through the output path, as in a real terminal.

| Key | Bytes sent |
|---|---|
| Printable Unicode (≥ 32) | the character |
| Ctrl + key (`wxMOD_RAW_CONTROL`) | `key − 64`, for example Ctrl-C → 0x03 |
| Tab, Return | 0x09, 0x0D |
| Arrow keys | `ESC [ A/B/C/D` (`ARROW_UP`, `ARROW_DOWN`, `ARROW_RIGHT`, `ARROW_LEFT` in `include/constants.h`) |

## Resize path

`Terminal::onResize` (`wxEVT_SIZE`) works out the new rows and columns from the window size and the font size. It calls `grid.resizeRenderGrid` and tells the shell the new size with `ioctl(pty_master, TIOCSWINSZ)`, which makes the kernel send `SIGWINCH` to the shell.
