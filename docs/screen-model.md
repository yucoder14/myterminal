# Screen model

[← Architecture](../ARCHITECTURE.md)

| File | Type | Role |
|---|---|---|
| `include/values/Cell.h` | `struct Cell` | One character: `char keycode`, where `0` means empty. Header only. |
| `include/layers/Screen.h` | `class Screen` | Abstract interface implemented by both screens |
| `include/layers/LineBuffer.h`, `src/layers/LineBuffer.cpp` | `class LineBuffer : public Screen` | Main screen: logical lines and scrollback, reflowed to the current width |
| `include/layers/Grid.h`, `src/layers/Grid.cpp` | `class Grid : public Screen` | Alternate screen: a fixed `rows × cols` grid |
| `include/layers/RenderGrid.h`, `src/layers/RenderGrid.cpp` | `class RenderGrid` | Owns both screens, dispatches tokens and CSI commands to the active one |

## The `Screen` interface

`Screen` has two layers.

**Virtual primitives**, implemented by each screen. Every one is in **visual** coordinates, meaning screen rows and columns at the current size:

- **Writing and moving:** `putChar`, `lineFeed`, `carriageReturn`, `backspace`, `moveCursor(row, col)`
- **Erasing:** `eraseInLine(EraseMode)`, `eraseInDisplay(EraseMode)`, `deleteChars(std::size_t count)`. `EraseMode` (`include/values/EraseMode.h`) is `TO_END`, `TO_START` (cursor included), `ALL` or `SCROLLBACK`; its values equal the CSI `J`/`K` parameter, so `eraseLine` and `eraseDisplay` convert with a `static_cast`, and any other value is ignored. `eraseInLine` ignores `SCROLLBACK`.
- **Reading:** `cellAt(row, col)` returns `const Cell *`, which is **null for an empty or out-of-range cell**; `cursor(row &, col &)`. Both read what is drawn: on the main screen that is the scrolled view, and `cursor` gives row `-1` when the cursor is not in it.
- **Sizing:** `resize(rows, cols)`

**Non-virtual handlers**, written once in `src/layers/Screen.cpp` in terms of the primitives (the template-method pattern). They give `RenderGrid`'s dispatch tables one uniform signature per table:

- **Token handlers**, `void (const PtyData &)`: `onPrintable`, `onBackspace`, `onTab`, `onCarriageReturn`, `onNewline`
- **CSI handlers**, `void (const ParsedAnsi &)`: `cursorUp`, `cursorDown`, `cursorForward`, `cursorBackward`, `cursorToColumn`, `cursorToRow`, `cursorToPosition`, `eraseDisplay`, `eraseLine`, `deleteCharacters`

The CSI handlers read their arguments through `ParsedAnsi`'s methods (`csi.count()`, `csi.position(0)`, `csi.arg(0, 0)`), so `Screen` holds screen logic only. See [ansi-handling.md](ansi-handling.md).

The handlers are deliberately named differently from the primitives (`eraseDisplay` versus `eraseInDisplay`), so no overload hides another.

`RenderGrid` and `wxTerminal::render` only ever use this interface, so neither needs to know which screen is active. Each screen owns its own cursor. Switching screens therefore keeps the main screen's cursor without any explicit save or restore.

Out-of-range reads cannot happen. `cellAt` checks its bounds and returns null, both screens clamp `moveCursor`, and `Grid` clamps its cursor on resize.

## `LineBuffer`: logical lines with reflow

The stored data does not depend on the window width.

- `std::vector<std::vector<Cell>> lines` holds **logical lines** of any length. A logical line ends only at a real newline. Text that runs past the right edge does not wrap in storage; the line simply gets longer.
- Wrapping is worked out when the screen is laid out. At width `w`, visual row `k` of a line is cells `[k*w, (k+1)*w)`, and a line takes `max(1, ceil(length / w))` visual rows.
- `resize(rows, cols)` only stores the new size. The next layout re-wraps every line to the new width, so **resizing reflows the text** and never loses content.

### Viewport layout

The viewport is the **last `height` visual rows**. `layout()` walks the logical lines backwards from the last one and collects `(line, segment)` pairs until `height` rows are filled, so it only visits the visible lines. If there is less content than the screen holds, the content sits at the top with blank rows below it.

The result is a `std::vector<std::optional<Row>>`, one entry per visual row, where `Row` is `std::pair<std::size_t, std::size_t>` (line, segment) and `std::nullopt` marks a blank row below the content. It is cached in `visible_rows` and rebuilt only after a change (`layout_dirty`).

### Scrolling the view

The **screen** (the bottom `height` rows from `layout()`) is what the shell addresses: `moveCursor`, the erases and `screenCursor` work on it. The **view** is what `cellAt` and `cursor` show. `view_top`, a `std::optional<Row>`, anchors the view by its top row. When it is empty, the view *follows the bottom* and `viewport()` simply returns `layout()`. Otherwise `viewport()` walks forward from `view_top` for `height` rows, caching the result in `view_rows` until `view_dirty` is set. `markDirty()` sets both `layout_dirty` and `view_dirty`, and every change to the buffer calls it.

- `scrollView(rows)` moves the anchor one visual row at a time: up to the previous segment or the last row of the previous line, stopping at `(0, 0)`; down to the next segment or line. If the anchor ends at or below the screen's top row (`followsBottom()`), it is cleared and the view follows the bottom again. When there is no history, scrolling up lands on the screen's top row, so nothing changes.
- **New output does not move a scrolled view.** Output only appends below the anchor, so the same lines stay on screen. Typing a key calls `scrollViewToBottom()` (from `wxTerminal::processKeyPress`).
- `resize` clamps the anchor's segment to the line's new row count, then checks `followsBottom()`. `eraseInDisplay(SCROLLBACK)` removes lines in front of the anchor, so it returns to the bottom. `RenderGrid` also returns the main screen to the bottom when switching to the alternate screen.

- **Index types:** inside `LineBuffer`, sizes and indices (`width`, `height`, `cursor_line`, `cursor_offset`, layout entries, loop counters) are `std::size_t`, matching `std::vector::size()`, so no casts are needed. The `Screen` interface stays `int`, because CSI moves such as `cursorUp` can compute a negative row before clamping. `moveCursor` and `cellAt` reject or clamp negative values once at entry, and `cursor()` hands the position back as `int`.

### Cursor

The cursor is stored **logically**, as `(cursor_line, cursor_offset)`. Its visual row and column come from the layout: the segment is `offset / w` and the column is `offset % w`.

**Pending wrap.** After a character is written in the last column, `cursor_offset` is a multiple of `w`. Because `pending_wrap` is set, the cursor is still shown on the last column of the row it just filled, as xterm's autowrap does. The next character goes on the next visual row, and a carriage return goes back to the start of the row that was just filled. Without this, every full-width line would be followed by a blank row.

### Operations

| Operation | Behavior |
|---|---|
| `putChar` | Writes at `cursor_offset`, padding the line with empty cells if it is shorter, then advances the offset |
| `carriageReturn` | Moves to the start of the cursor's **visual** row, not the start of the logical line |
| `lineFeed` | Moves down one visual row: to the next segment of the same wrapped line if there is one, otherwise to the next logical line, appending one at the end |
| `backspace` | Moves one column left within the visual row |
| `moveCursor(r, c)` | Maps the visual position to a logical one through the viewport. If row `r` is below the content, empty lines are appended. |
| `eraseInLine` | Truncates the line if the erased range reaches its end; otherwise blanks the cells |
| `eraseInDisplay` | `TO_END`: truncates from the cursor and replaces everything below with as many empty rows as it occupied, so nothing visible moves. `TO_START`: blanks from the top of the screen to the cursor. `ALL` (`clear`): appends `height` empty lines, which pushes the visible text into scrollback, then puts the cursor back at the same screen position. `SCROLLBACK`: removes the scrollback above the viewport. |
| `deleteChars(n)` | Deletes `n` cells within the visual row. If more segments follow in the same line, blanks are inserted at the end of the row so they don't shift. |

## `Grid`: the fixed alternate screen

Full-screen programs (vim, less, top) switch to the alternate screen with `CSI ?1049h`. They address absolute cells and redraw everything on `SIGWINCH`, so this screen is a plain `rows × cols` grid with no reflow and no scrollback.

- `putChar` uses the same pending-wrap rule. A line feed on the last row scrolls the grid up by one row.
- `resize` pads or truncates every row to the new width and the grid to the new height, then clamps the cursor.
- Entering the alternate screen clears it and homes the cursor. Leaving it makes the main screen active again, with its contents and cursor exactly as they were.

## Design choices

| Choice | Why |
|---|---|
| Logical lines, with wrapping worked out at layout time | The stored data does not depend on the width, so resizing can't corrupt it, and wrapped text re-wraps to the new width |
| Two screen classes behind one `Screen` interface | The main screen needs reflow and scrollback; full-screen programs need a fixed grid. Callers stay the same either way. |
| Cursor stored logically, shown visually | The cursor follows its text through a reflow |
| Viewport computed from the bottom | Only the visible lines are visited, however long the scrollback is |
| `cellAt` returns null instead of throwing | Drawing never depends on the grid and the window having the same size |
