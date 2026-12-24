# Mouse-wheel scrolling

[← Architecture](../../ARCHITECTURE.md)

On the main screen, the mouse wheel or trackpad moves the **view** through its history, and nothing is sent to the shell. On the alternate screen (vim, less, man, top), which has no history, each wheel row is sent to the program as an Up or Down arrow key, so the program scrolls its own content. A program that has turned on mouse reporting (vim with `mouse=a`) gets wheel events instead, on either screen; see [vim.md](vim.md).

## Event flow

```mermaid
sequenceDiagram
    participant OS as macOS wheel / trackpad
    participant WX as wx event loop
    participant T as wxTerminal
    participant TE as Terminal
    participant VP as Viewport
    participant RG as RenderGrid
    participant LB as LineBuffer
    OS->>WX: scroll gesture
    WX->>T: onMouseWheel(wxMouseEvent)
    T->>T: wheel_remainder += rotation, rows = whole deltas x lines per action
    T->>TE: wheel(rows, pointerAt(event))
    TE->>RG: mouseTracking(), altScreenActive()
    alt mouse reporting on
        TE-->>T: mouseReport(WHEEL_UP or WHEEL_DOWN), once per row
        T->>T: shell.write(reports)
    else alternate screen
        TE->>RG: appCursorKeys()
        TE-->>T: Up or Down arrow, once per row
        T->>T: shell.write(arrows)
    else main screen
        TE->>VP: scroll(rows)
        VP->>LB: screenTop(), rowAbove / rowBelow per row
        VP->>VP: top = anchor, cleared if it follows the bottom
        T->>WX: Refresh()
        WX->>T: render(wxPaintEvent)
        T->>TE: cellAt(row, col), cursor(row, col)
        TE->>VP: cellAt(row, col), cursor(row, col)
        VP->>LB: rows() walks rowBelow from top, cellAtRow, cursorRow
        VP-->>T: cells and cursor row (-1 if off the view)
    end
```

## Step by step

1. **The wheel event** (`wxTerminal::onMouseWheel`, `src/widgets/terminal/wxTerminal.cpp`, bound to `wxEVT_MOUSEWHEEL`). Horizontal events (`GetWheelAxis() != wxMOUSE_WHEEL_VERTICAL`) are dropped. `GetWheelRotation()` is added to `wheel_remainder`. Each whole `GetWheelDelta()` becomes `GetLinesPerAction()` rows, and the rest stays in `wheel_remainder`. A trackpad sends many small rotations, so without the remainder they would round to zero and be lost. A positive count scrolls up. A count of zero stops here. Otherwise it calls `terminal.wheel(rows, pointerAt(event))`, writes the bytes it returns to the shell, and calls `Refresh()`. `pointerAt` gives the cell under the pointer and the modifiers as a `MousePointer`.
2. **Choosing the target** (`Terminal::wheel`, `src/widgets/terminal/core/layers/Terminal.cpp`). It asks `RenderGrid::mouseTracking()`, then `RenderGrid::altScreenActive()` (`src/widgets/terminal/core/layers/RenderGrid.cpp`).
   - **Mouse reporting on** (any `MouseTracking` but `OFF`): it returns one wheel report per row from `mouseReport`, button 64 (`MouseButton::WHEEL_UP`) for a positive count and 65 (`WHEEL_DOWN`) for a negative one, at the cell under the pointer. vim scrolls the window under the pointer. The steps below do not apply.
   - **Alternate screen:** it returns an Up arrow (positive count) or a Down arrow (negative count) once per row, the same bytes as a typed arrow key (`Terminal::arrowBytes`). That is `ESC O A` / `ESC O B` (`APP_ARROW_UP`, `APP_ARROW_DOWN`) while the program has turned on application cursor keys (`CSI ? 1 h`, read through `RenderGrid::appCursorKeys()`), and `ESC [ A` / `ESC [ B` (`ARROW_UP`, `ARROW_DOWN`) otherwise. `less`, and so `man`, turns that mode on and ignores the `ESC [` form while it is on. The program scrolls and redraws, and the output path paints the result. To scroll forward, `less` writes the next line on the bottom row (a line feed there scrolls the `Grid` up). To scroll back, it moves to the top row and sends `ESC M` (reverse index), which scrolls the `Grid` down by one row, then writes the earlier line there. The steps below do not apply.
   - **Main screen:** it calls `Viewport::scroll(rows)` and returns nothing to send.
3. **Moving the anchor** (`Viewport::scroll`, `src/widgets/terminal/core/layers/Viewport.cpp`). It does nothing while the alternate screen is active. The anchor starts at `top`, or at the top row of the screen (`LineBuffer::screenTop()`, that is `layout()[0]`) if the view follows the bottom. If the screen has no top row, there is less than a screen of content and nothing happens. The anchor then moves one visual row per step, with `LineBuffer::rowAbove` and `LineBuffer::rowBelow`:
   - **up:** the previous segment of the same line, otherwise the last row (`lineRows - 1`) of the previous line; it stops at `(0, 0)`;
   - **down:** the next segment, otherwise segment 0 of the next line; it stops at the last line.

   The result becomes `top`. If it is at or below the screen's top row (`followsBottom()`), it is cleared, so the view follows the bottom again.
4. **Repaint.** `onMouseWheel` calls `Refresh()`. `wxTerminal::render` asks `terminal.cellAt(row, col)` for each cell and `terminal.cursor(row, col)` for the cursor, which pass to `Viewport::cellAt` and `Viewport::cursor`.
   - **Following the bottom** (no `top`, or the alternate screen): both read the active screen directly (`Screen::cellAt`, `Screen::cursor`).
   - **Scrolled back:** `Viewport::rows()` walks forward from `top` with `rowExists` and `rowBelow` for `height` visual rows, padding with `std::nullopt`. The walk is cached in `view_rows` until the anchor or `LineBuffer::revision()` changes. `cellAt` reads a row with `LineBuffer::cellAtRow`. `cursor` looks for `LineBuffer::cursorRow()` among the rows and returns row `-1` when it is not there; `Terminal::cursor` then returns false and `render` skips drawing it.

## State

| Member | Owner | Meaning |
|---|---|---|
| `wheel_remainder` | `wxTerminal` | Wheel rotation not yet turned into whole rows |
| `top` | `Viewport` | `std::optional<LineBuffer::Row>`: the `(line, segment)` at the top of the view; empty means the view follows the bottom |
| `seen_epoch` | `Viewport` | The main screen's `historyEpoch()` when the view was last updated |
| `view_rows`, `cached_top`, `cached_revision`, `cache_valid` | `Viewport` | Cached rows of the scrolled view, one `std::optional<Row>` per visual row, and what they were built from |
| `revision_count` | `LineBuffer` | Incremented by `markDirty()`, which every change to the buffer calls; read through `revision()` |
| `history_epoch` | `LineBuffer` | Incremented when `ESC [ 3 J` removes lines; read through `historyEpoch()` |

## Screen and view

`LineBuffer` knows only the **screen**, `layout()`: the bottom `height` visual rows. This is what the shell addresses. `moveCursor`, `eraseInDisplay`, `cellAt` and `cursor` work on it, whether or not the user has scrolled, so the CSI handlers in `Screen` (`cursorUp` and the others, built on `cursor`) move the cursor correctly while the user is scrolled back.

The **view**, what is drawn, belongs to `Viewport`. It reads the main screen's rows through the const row API (`screenTop`, `rowAbove`, `rowBelow`, `rowExists`, `cellAtRow`, `cursorRow`, `clampRow`) and never changes the screen.

The view is anchored by its **top** row, not by a distance from the bottom. Output only adds rows below the anchor, so while the user is scrolled back, new output leaves the visible lines where they are.

## Returning to the bottom

| Trigger | Where | What happens |
|---|---|---|
| Scrolling down to the screen's top row | `Viewport::scroll` → `followsBottom()` | `top` is cleared |
| A key that sends bytes | `wxTerminal::processKeyPress` → `wxTerminal::type` → `Terminal::typeText` / `typeArrow` → `Viewport::scrollToBottom` | The view returns to the bottom before the bytes are written |
| `ESC [ 3 J` (erase scrollback) | `LineBuffer::eraseInDisplay(EraseMode::SCROLLBACK)` increments `history_epoch`; `Viewport::update` sees it | The lines before the anchor are gone, so the view returns to the bottom |
| Switching to the alternate screen | `Viewport::update`, called by `Terminal::feed` after `formatRawData` | `top` is cleared while the alternate screen is active, so leaving vim shows the live screen |

`clear` (`EraseMode::ALL`) only appends empty lines, so a scrolled view stays where it is.

## Resizing while scrolled

A resize changes how lines wrap, so the anchor's segment may no longer exist. `Terminal::resize` calls `RenderGrid::resize`, then `Viewport::update`, which clamps `top` with `LineBuffer::clampRow` (the segment to `lineRows - 1`, the line to the last line) and checks `followsBottom()`. The view stays on the same logical line.

## Limits

- The history is never trimmed.
- There is no scrollbar and no key binding for scrolling.
- On the alternate screen, without mouse reporting, the wheel sends arrow keys, so a program that reads them as cursor movement (vim with `mouse=`) moves the cursor rather than scrolling the window.

See [known-issues.md](../known-issues.md).
