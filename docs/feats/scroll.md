# Mouse-wheel scrolling

[← Architecture](../../ARCHITECTURE.md)

On the main screen, the mouse wheel or trackpad moves the **view** through its history, and nothing is sent to the shell. On the alternate screen (vim, less, man, top), which has no history, each wheel row is sent to the program as an Up or Down arrow key, so the program scrolls its own content. A program that has turned on mouse reporting (vim with `mouse=a`) gets wheel events instead, on either screen; see [vim.md](vim.md).

## Event flow

```mermaid
sequenceDiagram
    participant OS as macOS wheel / trackpad
    participant WX as wx event loop
    participant T as wxTerminal
    participant RG as RenderGrid
    participant LB as LineBuffer
    OS->>WX: scroll gesture
    WX->>T: onMouseWheel(wxMouseEvent)
    T->>T: wheel_remainder += rotation, rows = whole deltas x lines per action
    T->>RG: mouseTracking(), altScreenActive()
    alt mouse reporting on
        T->>T: reportMouse(WHEEL_UP or WHEEL_DOWN, once per row)
    else alternate screen
        T->>RG: appCursorKeys()
        T->>T: shell.write(Up or Down arrow, once per row)
    else main screen
        T->>RG: scrollView(rows)
        RG->>LB: scrollView(rows)
        LB->>LB: move view_top, view_dirty = true
        T->>WX: Refresh()
        WX->>T: render(wxPaintEvent)
        T->>LB: cellAt(row, col)
        LB->>LB: viewport() rebuilds view_rows from view_top
        T->>RG: viewCursor(row, col)
        RG->>LB: viewCursor(row, col)
        LB-->>T: cells and cursor row (-1 if off the view)
    end
```

## Step by step

1. **The wheel event** (`wxTerminal::onMouseWheel`, `src/gui/wxTerminal.cpp`, bound to `wxEVT_MOUSEWHEEL`). Horizontal events (`GetWheelAxis() != wxMOUSE_WHEEL_VERTICAL`) are dropped. `GetWheelRotation()` is added to `wheel_remainder`. Each whole `GetWheelDelta()` becomes `GetLinesPerAction()` rows, and the rest stays in `wheel_remainder`. A trackpad sends many small rotations, so without the remainder they would round to zero and be lost. A positive count scrolls up. A count of zero stops here.
2. **Choosing the target.** `wxTerminal` asks `RenderGrid::mouseTracking()`, then `RenderGrid::altScreenActive()` (`src/layers/RenderGrid.cpp`).
   - **Mouse reporting on** (any `MouseTracking` but `OFF`): it sends one wheel event per row through `reportMouse`, button 64 (`MouseButton::WHEEL_UP`) for a positive count and 65 (`WHEEL_DOWN`) for a negative one, at the cell under the pointer. vim scrolls the window under the pointer. The steps below do not apply.
   - **Alternate screen:** it writes an Up arrow (positive count) or a Down arrow (negative count) to the shell once per row, the same bytes as a typed arrow key. That is `ESC O A` / `ESC O B` (`APP_ARROW_UP`, `APP_ARROW_DOWN`) while the program has turned on application cursor keys (`CSI ? 1 h`, read through `RenderGrid::appCursorKeys()`), and `ESC [ A` / `ESC [ B` (`ARROW_UP`, `ARROW_DOWN`) otherwise. `less`, and so `man`, turns that mode on and ignores the `ESC [` form while it is on. The program scrolls and redraws, and the output path paints the result. To scroll forward, `less` writes the next line on the bottom row (a line feed there scrolls the `Grid` up). To scroll back, it moves to the top row and sends `ESC M` (reverse index), which scrolls the `Grid` down by one row, then writes the earlier line there. The steps below do not apply.
   - **Main screen:** it calls `RenderGrid::scrollView(rows)`, which forwards to `main_screen` (it also checks `active == &main_screen`).
3. **Moving the anchor** (`LineBuffer::scrollView`, `src/layers/LineBuffer.cpp`). The anchor starts at `view_top`, or at the top row of the screen (`layout()[0]`) if the view follows the bottom. If `layout()[0]` is empty, there is less than a screen of content and nothing happens. The anchor then moves one visual row per step:
   - **up:** the previous segment of the same line, otherwise the last row (`lineRows - 1`) of the previous line; it stops at `(0, 0)`;
   - **down:** the next segment, otherwise segment 0 of the next line; it stops at the last line.

   The result becomes `view_top`. If it is at or below the screen's top row (`followsBottom()`), it is cleared, so the view follows the bottom again. `view_dirty` is set.
4. **Repaint.** `onMouseWheel` calls `Refresh()`. `wxTerminal::render` asks the active screen for `cellAt(row, col)`, and `RenderGrid::viewCursor(row, col)` for the cursor, which on the main screen goes to `LineBuffer::viewCursor`. Both read `LineBuffer::viewport()`. If `view_top` is empty, `viewport()` returns `layout()`. Otherwise it walks forward from `view_top` for `height` visual rows, padding with `std::nullopt`, and caches them in `view_rows` until `view_dirty` is set again. `viewCursor` returns row `-1` when the cursor's row is not in the view, and `render` then skips drawing it.

## State

| Member | Owner | Meaning |
|---|---|---|
| `wheel_remainder` | `wxTerminal` | Wheel rotation not yet turned into whole rows |
| `view_top` | `LineBuffer` | `std::optional<Row>`: the `(line, segment)` at the top of the view; empty means the view follows the bottom |
| `view_rows` | `LineBuffer` | Cached rows of the scrolled view, one `std::optional<Row>` per visual row |
| `view_dirty` | `LineBuffer` | `view_rows` must be rebuilt |
| `markDirty()` | `LineBuffer` | Sets `layout_dirty` and `view_dirty`; called by every change to the buffer |

## Screen and view

`LineBuffer` keeps two sets of rows:

- the **screen**, `layout()`: the bottom `height` visual rows. This is what the shell addresses. `moveCursor`, `eraseInDisplay` and `cursor` work on it, whether or not the user has scrolled, so the CSI handlers in `Screen` (`cursorUp` and the others, built on `cursor`) move the cursor correctly while the user is scrolled back.
- the **view**, `viewport()`: what is drawn. `cellAt` and `cursor` read it.

The view is anchored by its **top** row, not by a distance from the bottom. Output only adds rows below the anchor, so while the user is scrolled back, new output leaves the visible lines where they are.

## Returning to the bottom

| Trigger | Where | What happens |
|---|---|---|
| Scrolling down to the screen's top row | `LineBuffer::scrollView` → `followsBottom()` | `view_top` is cleared |
| A key that sends bytes | `wxTerminal::processKeyPress` → `RenderGrid::scrollViewToBottom` | The view returns to the bottom before the bytes are written |
| `ESC [ 3 J` (erase scrollback) | `LineBuffer::eraseInDisplay(EraseMode::SCROLLBACK)` | The lines before the anchor are removed, so the view returns to the bottom |
| Switching to the alternate screen | `RenderGrid::setPrivateMode` | The main screen is returned to the bottom, so leaving vim shows the live screen |

`clear` (`EraseMode::ALL`) only appends empty lines, so a scrolled view stays where it is.

## Resizing while scrolled

A resize changes how lines wrap, so the anchor's segment may no longer exist. `LineBuffer::resize` clamps `view_top`'s segment to the line's new row count (`lineRows - 1`), then checks `followsBottom()`. The view stays on the same logical line.

## Limits

- The history is never trimmed.
- There is no scrollbar and no key binding for scrolling.
- On the alternate screen, without mouse reporting, the wheel sends arrow keys, so a program that reads them as cursor movement (vim with `mouse=`) moves the cursor rather than scrolling the window.

See [known-issues.md](../known-issues.md).
