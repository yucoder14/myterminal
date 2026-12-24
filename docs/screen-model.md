# Screen model

[← Architecture](../ARCHITECTURE.md)

| File | Type | Role |
|---|---|---|
| `include/widgets/terminal/core/values/Cell.h` | `struct Cell`, `struct Style`, `enum class CellWidth` | A cell is one character, `char32_t keycode` (`0` means no character), the `Style style` it is drawn with (foreground and background `Color` and seven attribute flags), its `CellWidth width` (`NARROW`, the `WIDE` left half of a two-column character, or the `SPACER` right half) and the combining marks attached to it (`std::u32string combining`). Header only. |
| `include/widgets/terminal/core/values/Color.h` | `struct Color`, `enum class ColorKind` | Default, palette index or RGB colour. Header only. |
| `include/widgets/terminal/core/layers/Screen.h` | `class Screen` | Abstract interface implemented by both screens |
| `include/widgets/terminal/core/layers/LineBuffer.h`, `src/widgets/terminal/core/layers/LineBuffer.cpp` | `class LineBuffer : public Screen` | Main screen: logical lines and scrollback, reflowed to the current width |
| `include/widgets/terminal/core/layers/Grid.h`, `src/widgets/terminal/core/layers/Grid.cpp` | `class Grid : public Screen` | Alternate screen: a fixed `rows × cols` grid |
| `include/widgets/terminal/core/layers/RenderGrid.h`, `src/widgets/terminal/core/layers/RenderGrid.cpp` | `class RenderGrid` | Owns both screens, dispatches tokens and CSI commands to the active one |
| `include/widgets/terminal/core/layers/Viewport.h`, `src/widgets/terminal/core/layers/Viewport.cpp` | `class Viewport` | Keeps the scroll position; reads the `RenderGrid` through a `const` reference and gives the cells and cursor to draw |
| `include/widgets/terminal/core/layers/Terminal.h`, `src/widgets/terminal/core/layers/Terminal.cpp` | `class Terminal` | Facade over the parser, `RenderGrid` and `Viewport`: the only part of the core `wxTerminal` talks to |

## The `Screen` interface

`Screen` has two layers.

**Virtual primitives**, implemented by each screen. Every one is in **visual** coordinates, meaning screen rows and columns at the current size:

- **Writing and moving:** `putChar(c, columns)` (1 or 2 columns), `combineChar(mark)` (attaches a combining mark to the previous character), `lineFeed`, `reverseIndex`, `carriageReturn`, `backspace`, `moveCursor(row, col)`
- **Erasing and editing a row:** `eraseInLine(EraseMode)`, `eraseInDisplay(EraseMode)`, `deleteChars(std::size_t count)`, `insertChars(std::size_t count)`, `eraseChars(std::size_t count)`. `EraseMode` (`include/widgets/terminal/core/values/Commands.h`) is `TO_END`, `TO_START` (cursor included), `ALL` or `SCROLLBACK`; its values equal the CSI `J`/`K` parameter, so `eraseLine` and `eraseDisplay` convert with a `static_cast`, and any other value is ignored. `eraseInLine` ignores `SCROLLBACK`.
- **Reading:** `cellAt(row, col)` returns `const Cell *`, which is **null for an empty or out-of-range cell**; `cursor(row &, col &)`. Both read the screen the shell addresses, because the CSI handlers build their moves on `cursor`. `wxTerminal` does not draw from them directly: it draws through `Terminal::cellAt` and `Terminal::cursor`, which go to `Viewport::cellAt` and `Viewport::cursor`, which read the active screen when the view follows the bottom and the scrolled rows of the main screen otherwise, with row `-1` when the cursor is not in the view (see [feats/scroll.md](feats/scroll.md)).
- **Scroll region and rows:** `setScrollRegion(top, bottom)` (0-based, clamped by the screen), `insertRows(count)`, `deleteRows(count)`, `scrollRegionUp(count)`, `scrollRegionDown(count)`. Only `Grid` implements them fully; see below.
- **Sizing:** `resize(rows, cols)`, `rowCount()` (the number of rows, which `setMargins` uses for a missing bottom margin)

**Non-virtual handlers**, written once in `src/widgets/terminal/core/layers/Screen.cpp` in terms of the primitives (the template-method pattern). They give `RenderGrid`'s dispatch tables one uniform signature per table:

- **Token handlers**, `void (const PtyData &)`: `onPrintable` (asks `Utf8Codec::width` and calls `combineChar` for width 0, `putChar` otherwise), `onBackspace`, `onTab`, `onCarriageReturn`, `onNewline`, `onEscape`
- **CSI handlers**, `void (const ParsedAnsi &)`: `cursorUp`, `cursorDown`, `cursorForward`, `cursorBackward`, `cursorToColumn`, `cursorToRow`, `cursorToPosition`, `eraseDisplay`, `eraseLine`, `deleteCharacters`, `insertCharacters`, `eraseCharacters`, `setMargins`, `insertLines`, `deleteLines`, `scrollContentUp`, `scrollContentDown`

The CSI handlers read their arguments through `ParsedAnsi`'s methods (`csi.count()`, `csi.position(0)`, `csi.arg(0, 0)`), so `Screen` holds screen logic only. See [ansi-handling.md](ansi-handling.md).

`Screen` holds two pieces of state of its own, both private:

- the position saved by `ESC 7` (`saved_row`, `saved_col`), which `ESC 8` restores. Each screen therefore has its own saved cursor, as in xterm. The pen saved with it lives in `RenderGrid`'s `Pen` (one slot per screen), because restoring it must change the terminal-wide pen.
- a copy of the **pen**, the style new characters are written with. `RenderGrid` owns the pen (a `Pen` object) and sets its style on both screens with the public `setPen`. Subclasses read it through the protected `getPen()`, and `blankCell()` gives the cell an erase writes: keycode 0 with only the pen's background (background color erase). `putChar` writes the character with the pen's style. See [feats/colors.md](feats/colors.md).

The primitives stay the only thing a screen class implements.

The handlers are deliberately named differently from the primitives (`eraseDisplay` versus `eraseInDisplay`), so no overload hides another.

`RenderGrid` and `Viewport` only ever use this interface, so neither needs to know which screen is active. Each screen owns its own cursor. Switching screens therefore keeps the main screen's cursor without any explicit save or restore.

`cellAt` returns null for a cell that is keycode 0 with the default style, `NARROW` and without marks, so a coloured blank or a spacer is still returned.

**Wide characters** take two cells, a `WIDE` lead and a `SPACER`. Both screens keep a pair whole: whatever writes or edits either half (`putChar`, the erase ranges, `deleteChars`, `insertChars`) first blanks both halves (`breakWide`). The end-to-end trace is in [feats/unicode.md](feats/unicode.md).

Out-of-range reads cannot happen. `cellAt` checks its bounds and returns null, both screens clamp `moveCursor`, and `Grid` clamps its cursor on resize.

## `LineBuffer`: logical lines with reflow

The stored data does not depend on the window width.

- `std::vector<Line> lines` holds **logical lines** of any length. A `Line` is its `std::vector<Cell> cells` plus `wide_cells`, the number of `WIDE` cells in it. A logical line ends only at a real newline. Text that runs past the right edge does not wrap in storage; the line simply gets longer.
- Wrapping is worked out when the screen is laid out. At width `w`, visual row `k` of a line with no wide characters is cells `[k*w, (k+1)*w)`, and the line takes `max(1, ceil(length / w))` visual rows.
- **Wide characters never straddle two rows.** If the last cell of a row would be the lead of a wide character, the row ends one cell early (`segmentEnd`) and leaves its last column blank. `segmentBegin(line, segment)` and `segmentOf(line, offset)` walk the rows this way; a line with `wide_cells == 0` uses the plain arithmetic above.
- `resize(rows, cols)` only stores the new size. The next layout re-wraps every line to the new width, so **resizing reflows the text** and never loses content.

### Screen layout

The screen is the **last `height` visual rows**. `layout()` walks the logical lines backwards from the last one and collects `(line, segment)` pairs until `height` rows are filled, so it only visits the visible lines. If there is less content than the screen holds, the content sits at the top with blank rows below it.

The result is a `std::vector<std::optional<Row>>`, one entry per visual row, where `Row` is `std::pair<std::size_t, std::size_t>` (line, segment) and `std::nullopt` marks a blank row below the content. It is cached in `visible_rows` and rebuilt only after a change (`layout_dirty`).

- **Index types:** inside `LineBuffer`, sizes and indices (`width`, `height`, `cursor_line`, `cursor_offset`, layout entries, loop counters) are `std::size_t`, matching `std::vector::size()`, so no casts are needed. The `Screen` interface stays `int`, because CSI moves such as `cursorUp` can compute a negative row before clamping. `moveCursor` and `cellAt` reject or clamp negative values once at entry, and `cursor()` hands the position back as `int`.

### Rows for the view

`LineBuffer` keeps only the **screen** that the shell addresses (`layout()`, the bottom `height` rows). The scrolled **view** belongs to `Viewport` (`include/widgets/terminal/core/layers/Viewport.h`), which holds its top row as a `(line, segment)` anchor and reads the main screen through a const row API on `LineBuffer`:

- **Navigation:** `screenTop()` (`layout()[0]`, empty with less than a screen of content), `rowAbove(row &)` and `rowBelow(row &)` (one visual row per call, false at the ends), `rowExists(row)`.
- **Reading:** `cellAtRow(row, col)` (null for an empty or out-of-range cell, like `cellAt`), `cursorRow()` (the cursor's `(line, segment)`).
- **After a resize:** `clampRow(row)` clamps the line to the last line and the segment to `lineRows - 1`.
- **Change tracking:** `revision()` grows on every `markDirty()`, so `Viewport` knows when to rebuild its cached rows; `historyEpoch()` grows when `ESC [ 3 J` removes lines, so `Viewport::update` returns the view to the bottom.

`Row` (`std::pair<std::size_t, std::size_t>`) is public for this. The event flow, the state, and when the view returns to the bottom are in [feats/scroll.md](feats/scroll.md).

### Cursor

The cursor is stored **logically**, as `(cursor_line, cursor_offset)`. Its visual row and column come from the layout: the segment is `segmentOf(line, offset)` (`offset / w` without wide characters) and the column is the offset minus `segmentBegin` of that segment.

**Pending wrap.** After a character is written in the last column, `cursor_offset` is the start of the next segment. Because `pending_wrap` is set, the cursor is still shown on the last column of the row it just filled, as xterm's autowrap does. The next character goes on the next visual row, and a carriage return goes back to the start of the row that was just filled. Without this, every full-width line would be followed by a blank row.

### Operations

| Operation | Behavior |
|---|---|
| `putChar` | Writes at `cursor_offset`, padding the line with empty cells if it is shorter, then advances the offset by the character's width. A wide character writes the lead and a spacer. |
| `combineChar` | Appends the mark to the cell before `cursor_offset` (the lead, if that cell is a spacer), up to `MAX_COMBINING_MARKS` |
| `carriageReturn` | Moves to the start of the cursor's **visual** row, not the start of the logical line |
| `lineFeed` | Moves down one visual row: to the next segment of the same wrapped line if there is one, otherwise to the next logical line, appending one at the end |
| `backspace` | Moves one column left within the visual row |
| `reverseIndex` | Moves up one visual row (through `moveCursor`). On the top row it does nothing; see [known-issues.md](known-issues.md). |
| `moveCursor(r, c)` | Maps the visual position to a logical one through the screen layout. If row `r` is below the content, empty lines are appended. |
| `eraseInLine` | With the default background: truncates the line if the erased range reaches its end, otherwise blanks the cells. With a coloured pen background: fills the range with `blankCell()`, extending the line if needed. |
| `eraseInDisplay` | `TO_END`: truncates from the cursor (with a coloured pen background: fills to the end of the row) and replaces everything below with as many empty rows as it occupied, so nothing visible moves; with a coloured background the new rows are filled and reach the bottom of the screen. `TO_START`: blanks from the top of the screen to the cursor. `ALL` (`clear`): appends `height` empty lines, which pushes the visible text into scrollback, then puts the cursor back at the same screen position. `SCROLLBACK`: removes the scrollback above the screen and increments `history_epoch`. |
| `deleteChars(n)` | Deletes `n` cells within the visual row. If more segments follow in the same line, blanks are inserted at the end of the row so they don't shift. |
| `insertChars(n)` | Inserts `n` blanks at the cursor within the visual row; the cells pushed past the end of the row are dropped, so the line's later segments don't shift. Nothing happens past the end of the line. |
| `eraseChars(n)` | Blanks up to `n` cells from the cursor, stopping at the end of the visual row, without shifting. |
| `setScrollRegion` | Only homes the cursor (for a valid region). The main screen has no scroll region; see [known-issues.md](known-issues.md). |
| `insertRows`, `deleteRows`, `scrollRegionUp`, `scrollRegionDown` | Do nothing; see [known-issues.md](known-issues.md). |

## `Grid`: the fixed alternate screen

Full-screen programs (vim, less, top) switch to the alternate screen with `CSI ?1049h`. They address absolute cells and redraw everything on `SIGWINCH`, so this screen is a plain `rows × cols` grid with no reflow and no scrollback.

- **Scroll region.** `top_margin` and `bottom_margin` bound the rows that scroll; they start as the whole grid. `setScrollRegion(top, bottom)` (`CSI t;b r`) clamps both to the grid; if `top < bottom` it sets them and homes the cursor, otherwise it changes nothing.
- **Shifting rows.** Two private helpers move rows within the region and nothing else. `shiftUp(top, n)` erases rows `[top, top + k)` and inserts `k` blank rows ending at `bottom_margin`; `shiftDown(top, n)` erases the last `k` rows of the region and inserts `k` blank rows at `top`. `k` is `regionCount(top, n)`, `n` capped at the rows from `top` to `bottom_margin`. Rows outside the margins never move.
- Erases, the blanks `deleteChars` and `insertChars` insert, and the rows the shifts bring in are `blankCell()`, so they take the pen's background. `resize` pads with default cells.
- `putChar` uses the same pending-wrap rule. A wide character that does not fit in the last column wraps first; on a 1-column grid it is stored as narrow. `combineChar` adds the mark to the cell before the cursor, or to the cursor's cell while a wrap is pending. A line feed on the bottom margin scrolls the region up (`shiftUp(top_margin, 1)`); elsewhere it moves down one row, stopping at the last row. A reverse index (`ESC M`) on the top margin scrolls the region down (`shiftDown(top_margin, 1)`); elsewhere it moves up one row, stopping at row 0. Both clear the pending wrap.
- `insertRows(n)` (`CSI L`) is `shiftDown(cursor_row, n)` and `deleteRows(n)` (`CSI M`) is `shiftUp(cursor_row, n)`; both do nothing when the cursor is outside the margins, and move the cursor to column 0. `scrollRegionUp`/`Down` (`CSI S`/`T`) shift from `top_margin` and leave the cursor alone. vim draws `Ctrl-E`, `dd`, `O` and split windows with these.
- `insertChars(n)` (`CSI @`) inserts blanks at the cursor and cuts the row back to `cols`; `eraseChars(n)` (`CSI X`) blanks cells from the cursor without shifting.
- `resize` pads or truncates every row to the new width and the grid to the new height, clears a wide lead cut off at the new right edge, resets the margins to the whole grid, then clamps the cursor.
- Entering the alternate screen resets the margins, clears it and homes the cursor. Leaving it makes the main screen active again, with its contents and cursor exactly as they were.

## Design choices

| Choice | Why |
|---|---|
| Logical lines, with wrapping worked out at layout time | The stored data does not depend on the width, so resizing can't corrupt it, and wrapped text re-wraps to the new width |
| Two screen classes behind one `Screen` interface | The main screen needs reflow and scrollback; full-screen programs need a fixed grid. Callers stay the same either way. |
| Cursor stored logically, shown visually | The cursor follows its text through a reflow |
| Screen layout computed from the bottom | Only the visible lines are visited, however long the scrollback is |
| `cellAt` returns null instead of throwing | Drawing never depends on the grid and the window having the same size |
