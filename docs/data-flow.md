# Data flow traces

[← Architecture](../ARCHITECTURE.md)

## Startup

```
IMPLEMENT_APP(MyApp)                       src/main.cpp
  └─ MyApp::OnInit()
       └─ new MyFrame("Test")              src/frame.cpp   (600×400 wxFrame)
            └─ new Terminal(this, …)       src/terminal.cpp
                 ├─ black background, wxBG_STYLE_PAINT
                 ├─ font: 15 pt teletype → fontWidth, fontHeight in pixels
                 ├─ rows = windowHeight / fontHeight, cols = windowWidth / fontWidth
                 ├─ grid.ResizeRenderGrid(rows, cols)
                 ├─ SpawnShell(): forkpty(); the child calls execvp("/bin/bash")
                 ├─ Bind(wxEVT_PAINT → Render)
                 ├─ Bind(wxEVT_CHAR  → ProcessKeyPress)
                 ├─ Bind(wxEVT_SIZE  → ReSize)
                 └─ wxTimer(1 ms), Bind(wxEVT_TIMER → Timer)
```

`MyFrame` puts the `Terminal` in a vertical `wxBoxSizer` with `wxEXPAND`, so the widget fills the frame and receives size events.

## Output path: from the shell to the screen

```mermaid
flowchart LR
    SH[bash, on the pty slave] -->|bytes| PM[ptyMaster fd]
    T[wxTimer, every 1 ms] --> TM[Terminal::Timer]
    TM -->|"waitpid(WNOHANG): shell still alive?"| SEL["select(ptyMaster, timeout 0)"]
    SEL -->|readable| RD[Terminal::ReadFromPty]
    PM --> RD
    RD -->|each byte| TOK[GetPtyData tokenizer]
    TOK -->|complete PtyData| Q[(deque&lt;PtyData&gt; rawData)]
    Q --> FMT[RenderGrid::FormatRawData]
    FMT --> DISP[RenderGrid::SetRenderGridElement]
    DISP -->|PRINTABLE / BS / TAB / CR / LF| G[active Grid]
    DISP -->|ANSI| ANSI[SetAnsi → ParseAnsiString → handlers]
    ANSI --> G
    FMT --> RF["Refresh()"]
    RF --> PAINT[Terminal::Render]
    PAINT -->|GetRenderGridElement for each visible cell| G
```

1. **Poll** (`Terminal::Timer`). Every timer tick runs `waitpid(shellPid, WNOHANG)`. If the shell has exited, the timer stops. Otherwise a zero-timeout `select()` checks whether `ptyMaster` has bytes waiting.
2. **Read** (`Terminal::ReadFromPty`). Up to 64 KiB is read into the `buf` member.
3. **Tokenize** (`GetPtyData`). Each byte is turned into a `PtyData` token, and complete tokens are pushed onto `rawData`. See [ansi-handling.md](ansi-handling.md).
4. **Apply** (`RenderGrid::FormatRawData`). This drains the queue in order. `SetRenderGridElement` dispatches each token on its `type`:
   - `PRINTABLE` → `SetPrintable`: write the cell and advance the caret. At the right edge it wraps: it calls `SetNewline` and sets `lineBreak` on the cell, marking a soft wrap.
   - `BACKSPACE` → `SetBackspace`: move the caret left.
   - `TAB` → `SetTab`: move 4 columns right.
   - `CARRAIGE` → `SetCarraige`: move to column 0.
   - `NEWLINE` → `SetNewline`: move down one row. When the caret passes the last row, a row is appended and the screen scrolls. See [screen-model.md](screen-model.md).
   - `ANSI` → `SetAnsi`. See [ansi-handling.md](ansi-handling.md).
   - `BELL` and `ESCAPE` are recognized and ignored.
5. **Paint** (`Terminal::Render`). `Refresh()` queues a paint event. `Render` clears the device context and walks the visible rows and columns. For each cell it calls `GetRenderGridElement(i, j)`, which adds `rowTop`, and draws the character with `DrawText` at `(col × fontWidth, row × fontHeight)`. Cells marked as soft wraps are drawn in red as a debugging aid. Finally it draws a filled rectangle at the render caret to show the cursor.

## Input path: from the keyboard to the shell

`Terminal::ProcessKeyPress` (`wxEVT_CHAR`) translates each key event into bytes and `write()`s them to `ptyMaster`. The widget never draws typed characters itself. They appear only when the shell echoes them back through the output path, as in a real terminal.

| Key | Bytes sent |
|---|---|
| Printable Unicode (≥ 32) | the character |
| Ctrl + key (`wxMOD_RAW_CONTROL`) | `key − 64`, for example Ctrl-C → 0x03 |
| Tab, Return | 0x09, 0x0D |
| Arrow keys | `ESC [ A/B/C/D`, from `include/constants.h` |

## Resize path

`Terminal::ReSize` (`wxEVT_SIZE`) works out the new rows and columns from the window size and the font size. It calls `grid.ResizeRenderGrid` and tells the shell the new size with `ioctl(ptyMaster, TIOCSWINSZ)`, which makes the kernel send `SIGWINCH` to the shell.
