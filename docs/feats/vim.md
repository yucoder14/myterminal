# Running vim

[← Architecture](../../ARCHITECTURE.md)

vim (and other full-screen programs: `less`, `top`, `htop`) draws on the alternate screen and expects more of the terminal than a shell does. It edits the screen in place instead of redrawing it, asks the terminal questions, and reads the mouse. This file traces each of those from the bytes vim sends to what the terminal does.

What vim 9 sends with `TERM=xterm-256color` and the default `defaults.vim` (`mouse=a`), taken from a recorded session:

| Sequence | Meaning | Handled by |
|---|---|---|
| `CSI ?1049 h` / `l` | alternate screen | `RenderGrid::setPrivateMode` (see [screen-model.md](../screen-model.md)) |
| `CSI t;b r` | scroll region (DECSTBM) | `Screen::setMargins` → `Grid::setScrollRegion` |
| `CSI n L` / `CSI n M` | insert / delete lines | `Screen::insertLines` / `deleteLines` → `Grid::insertRows` / `deleteRows` |
| `ESC M`, line feed on the bottom margin | scroll the region | `Grid::reverseIndex` / `lineFeed` |
| `CSI ?25 l` / `h` | hide / show the cursor while redrawing | `RenderGrid::cursor_visible` |
| `CSI 6 n`, `CSI > c` | where is the cursor, what terminal is this | `RenderGrid::answerRequest` → `replies` |
| `CSI ?1000 h`, `?1002 h`, `?1006 h` | report the mouse, with drags, in SGR form | `RenderGrid::mouse_tracking`, `mouse_sgr`; `Terminal::mouseReport` |
| `CSI ?1004 h` | report focus changes | `RenderGrid::focus_events`; `Terminal::focus` |
| `CSI ?2004 h` | bracketed paste | ignored (no paste yet) |
| `ESC P zz ESC \` | a DCS string (an xterm query) | dropped by `PtyParser` |
| `CSI > 4 ; 2 m`, `CSI ? 4 m` | modifyOtherKeys | ignored (a prefixed `m` is not SGR) |

The terminfo entry also promises `CSI n @` (insert characters), `CSI n X` (erase characters) and `CSI n S` / `T` (scroll up / down), which vim and readline use, so they are handled too.

## Scroll regions and line editing

```mermaid
sequenceDiagram
    participant V as vim
    participant P as PtyParser
    participant RG as RenderGrid
    participant S as Screen
    participant G as Grid
    V->>P: ESC [ 1 #59; 11 r
    P->>RG: ANSI token "1#59;11r"
    RG->>S: CSI_HANDLERS['r'] = setMargins
    S->>G: setScrollRegion(0, 10)
    G->>G: top_margin = 0, bottom_margin = 10, cursor home
    V->>P: ESC [ 11 #59; 1 H, LF
    RG->>G: lineFeed on bottom_margin
    G->>G: shiftUp(top_margin, 1): rows 0–10 move up, row 10 blank, row 11 (status line) stays
    V->>P: ESC [ 5 #59; 1 H, ESC [ 3 M
    RG->>S: deleteLines
    S->>G: deleteRows(3): shiftUp(4, 3) inside the region
```

1. **Setting the region** (`Screen::setMargins`, `src/widgets/terminal/core/layers/Screen.cpp`). The first argument is the top row (`csi.position(0)`); a missing or zero bottom is the last row (`rowCount() - 1`). `Grid::setScrollRegion` clamps both to the grid; a region of fewer than two rows is ignored, otherwise it sets `top_margin` and `bottom_margin` and homes the cursor. `CSI r` with no arguments restores the whole screen.
2. **Scrolling inside it** (`Grid::lineFeed`, `Grid::reverseIndex`). A line feed on `bottom_margin` calls `shiftUp(top_margin, 1)`; an `ESC M` on `top_margin` calls `shiftDown(top_margin, 1)`. Rows outside the region, such as vim's status and command lines, do not move. `Ctrl-E` and `Ctrl-Y` are drawn this way: vim sets the region to the text rows and sends one line feed or `ESC M` per line.
3. **Inserting and deleting lines** (`Grid::insertRows`, `Grid::deleteRows`). With the cursor inside the region, `CSI n L` shifts the rows from the cursor down (`shiftDown(cursor_row, n)`) and `CSI n M` shifts them up (`shiftUp(cursor_row, n)`), both stopping at `bottom_margin`. The cursor goes to column 0. Outside the region they do nothing. In the recording, `dd` was drawn with a region from the deleted line down plus one line feed, and `3dd` with a region plus `CSI 3 M`.
4. **Characters** (`Grid::insertChars`, `Grid::eraseChars`). `CSI n @` inserts blanks at the cursor and drops what is pushed past the right edge; `CSI n X` blanks cells without shifting. Every blank is `blankCell()`, so it takes the pen's background ([colors.md](colors.md)).

The rows a shift brings in, and the margins after `resize` and on entering the alternate screen (`RenderGrid::enterAltScreen` calls `setScrollRegion(0, height - 1)`), are described in [screen-model.md](../screen-model.md). The main screen has no scroll region: `LineBuffer::setScrollRegion` only homes the cursor and the row operations do nothing ([known-issues.md](../known-issues.md)). vim never uses them there.

The Lean model has the same margins and operations, with proofs that rows outside the margins never change (`insertRows_outside`, `deleteRows_outside`, `scrollRegion_outside`) and what each shift does row by row (`shiftUp_cells`, `shiftDown_cells`); see [verification.md](../verification.md).

## Answering requests

```mermaid
sequenceDiagram
    participant V as vim
    participant T as wxTerminal
    participant TE as Terminal
    participant RG as RenderGrid
    V->>T: ESC [ 6 n (via the pty)
    T->>TE: feed(bytes)
    TE->>RG: formatRawData
    RG->>RG: applyAnsi → answerRequest → reportStatus: replies += ESC [ row #59; col R
    TE->>RG: takeReplies()
    TE-->>T: ESC [ 12 #59; 1 R
    T->>V: shell.write(ESC [ 12 #59; 1 R)
```

`RenderGrid::applyAnsi` calls `answerRequest` before it ignores prefixed sequences. Final byte `n` without a prefix goes to `reportStatus`: `CSI 6 n` (`DeviceReport::CURSOR_POSITION`) appends `CSI row ; col R` with the active screen's cursor, 1-based; `CSI 5 n` (`DeviceReport::STATUS`) appends `ESC [ 0 n`. Final byte `c` goes to `reportAttributes`: `CSI c` appends `ESC [ ? 1 ; 2 c` (`PRIMARY_ATTRIBUTES_REPLY`) and `CSI > c` appends `ESC [ > 0 ; 10 ; 0 c` (`SECONDARY_ATTRIBUTES_REPLY`).

`RenderGrid` has no access to the shell, so the replies wait in `std::string replies`. `Terminal::feed` takes them with `takeReplies()` right after `formatRawData` and returns them, and `wxTerminal::OnReadWaiting` writes them to the shell. The program reads them as input, as if they had been typed.

## Mouse reporting

```mermaid
sequenceDiagram
    participant U as user
    participant T as wxTerminal
    participant TE as Terminal
    participant RG as RenderGrid
    participant V as vim
    V->>RG: ESC [ ? 1000 h, ESC [ ? 1006 h (mouse_tracking = PRESS, mouse_sgr)
    U->>T: left click at pixel (x, y)
    T->>TE: mouseReporting()
    T->>TE: onMouseButton → mouseButton(LEFT, pointerAt(event), false)
    TE->>TE: mouseReport(LEFT)
    TE-->>T: ESC [ < 0 #59; col #59; row M
    T->>V: shell.write(ESC [ < 0 #59; col #59; row M)
    U->>T: release
    T->>V: shell.write(ESC [ < 0 #59; col #59; row m)
```

1. **Modes** (`RenderGrid::setPrivateMode`). `CSI ?1000 h` sets `mouse_tracking` to `MouseTracking::PRESS` (presses and releases), `?1002 h` to `DRAG` (also motion while a button is held) and `?1003 h` to `MOTION` (all motion). `l` of any of them turns reporting off. `?1006 h` sets `mouse_sgr`, the encoding.
2. **Events** (`src/widgets/terminal/wxTerminal.cpp`). `onMouseButton` is bound to the left, middle and right down and up events; it focuses the window, and while reporting is on (`Terminal::mouseReporting()`) it captures the mouse on a press (so a drag outside the window still reports), releases it when no button is held, and writes what `Terminal::mouseButton` returns. `onMouseMotion` writes what `Terminal::mouseMotion` returns, given the button held. `Terminal::mouseMotion` (`src/widgets/terminal/core/layers/Terminal.cpp`) reports motion only in `DRAG` with a button held, or in `MOTION`, and only when the pointer enters a new cell (`last_mouse_row`, `last_mouse_col`, which `mouseButton` also sets). `onMouseWheel` sends wheel events while reporting is on (see [scroll.md](scroll.md)). With reporting off, button and motion events are skipped.
3. **Position.** `wxTerminal::pointerAt` divides the pointer's pixel position by the font size, clamps it to the grid, and adds the held modifiers, giving a `MousePointer` (`include/widgets/terminal/core/values/Mouse.h`).
4. **Encoding** (`Terminal::mouseReport`). The code is the `MouseButton` (`include/widgets/terminal/core/values/Mouse.h`: `LEFT` 0, `MIDDLE` 1, `RIGHT` 2, `WHEEL_UP` 64, `WHEEL_DOWN` 65), plus `MOUSE_SHIFT` (4), `MOUSE_ALT` (8) and `MOUSE_CONTROL` (16) for held modifiers, plus `MOUSE_MOTION_FLAG` (32) for motion.
   - **SGR** (`mouse_sgr`): `ESC [ <` code `;` column `;` row, then `M` for a press or motion and `m` for a release. Positions are 1-based and unlimited.
   - **Legacy**: `ESC [ M` and three bytes, `32 +` code, `32 +` column, `32 +` row. A release has no button and is sent as code 3 (`MouseButton::RELEASE`), as is motion with no button held. A position past 223 (`MOUSE_LEGACY_LAST`) cannot be encoded and is not sent.

## Focus reporting

`CSI ?1004 h` sets `focus_events`. `wxTerminal::onFocus`, bound to `wxEVT_SET_FOCUS` and `wxEVT_KILL_FOCUS`, writes what `Terminal::focus` returns: `ESC [ I` (`FOCUS_IN`) or `ESC [ O` (`FOCUS_OUT`) while `focus_events` is set, nothing otherwise. vim uses them to run its `FocusGained` and `FocusLost` autocommands and to check whether files changed on disk.

## Hiding the cursor

vim hides the cursor (`CSI ?25 l`) while it redraws and shows it again (`CSI ?25 h`) when done, so the cursor does not flicker across the screen. `RenderGrid` keeps the mode in `cursor_visible`, and `wxTerminal::render` draws the cursor only when `Terminal::cursor` returns true, which needs `cursorVisible()`.

## Control strings

vim queries the terminal with DCS strings, such as `ESC P zz ESC \`, and other programs set the window title with OSC strings, such as `ESC ] 0 ; title BEL`. `PtyParser` recognizes the five string introducers (`StringIntroducer`) after `ESC` and drops every byte up to BEL or the `ESC` of the terminator, so none of them is drawn. See [ansi-handling.md](../ansi-handling.md).

## Checking it

A vim session recorded per keystroke (scrolling with `Ctrl-E`/`Ctrl-Y`/`Ctrl-D`/`Ctrl-U`, `dd`, `O`, `5G`, `3dd`, `u`, `:set nu`, `x`, `I`, `:split`, `Ctrl-W w`, `G`, `gg`, `:vsplit`, `:q!`) was replayed through `PtyParser` and `RenderGrid`. After every keystroke the screen and cursor matched those of the reference emulator `pyte` fed the same bytes.

## Limits

- No scroll region on the main screen.
- No selection or copy, and no way to bypass mouse reporting.
- Bracketed paste is ignored, and the window title is never shown.

See [known-issues.md](../known-issues.md).
