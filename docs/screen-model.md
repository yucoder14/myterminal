# Screen model

[← Architecture](../ARCHITECTURE.md)

`Cell` is declared in `include/Cell.h` (header only). `Grid` is in `include/Grid.h` and `src/Grid.cpp`, and `RenderGrid` in `include/RenderGrid.h` and `src/RenderGrid.cpp`.

## `Cell`

`{ char keycode; bool line_break; }`

- A `keycode` of `'\0'` means the cell is empty.
- `line_break` marks the cell where a soft wrap happened.

## `Grid`: storage and scrollback

- `std::vector<std::vector<Cell>> grid` grows downward without limit. **The scrollback and the visible screen are one buffer.**
- `row_top` is the index of the first visible row. The visible screen is rows `row_top … row_top + height − 1`.
- `caret_x` and `caret_y` are absolute coordinates in the buffer, so `caret_y` includes the scrollback.
- The class exposes small primitives: get and set a cell, clear a cell, move or increment the caret, add a line, resize. It has no terminal semantics of its own.

### How scrolling works

When a newline moves `caret_y` past the last row, `RenderGrid::setNewline` calls `Grid::addNewLine(true)`. That appends an empty row and adds one to `row_top`. The viewport caret stays clamped to the bottom row. No data is copied.

## `RenderGrid`: viewport and interpreter

- It owns two `Grid`s, `main_grid` and `alt_grid`, and a pointer `render_grid` to whichever one is active.
- It keeps a second caret, `render_caret_x` and `render_caret_y`, in **viewport coordinates** (0 … height−1). The painter uses this one, and `Grid` keeps the absolute one.
- It is the only place that understands terminal semantics: the control characters, wrapping, scrolling and the CSI commands.
- `render_caret_x_prev` and `render_caret_y_prev` save the caret while the alternate screen is active.

### Two coordinate systems

| Coordinates | Owner | Range | Used by |
|---|---|---|---|
| Absolute | `Grid::caret_x/caret_y` | the whole buffer, scrollback included | writing cells |
| Viewport | `RenderGrid::render_caret_x/render_caret_y` | 0 … visible height − 1 | painting the cursor, ANSI arithmetic |

They relate by `absolute_row = viewport_row + row_top`. **Every operation that moves the caret has to update both.**

### Alternate screen

`CSI ?1049h` saves the viewport caret and points `render_grid` at `alt_grid`. `CSI ?1049l` points it back at `main_grid` and restores the caret. Full-screen programs such as vim, less and top draw on `alt_grid`, so the main screen and its scrollback come back exactly as they were when the program exits.

## Design choices

| Choice | Why |
|---|---|
| A 2-D `vector` that only grows | Scrolling is easy: append a row and move `row_top`. The history is kept, so the screen can be redrawn after a resize or a font change (see `notes.md`, "Scrolling" and "Data Structure Ideas"). |
| An offset (`row_top`) instead of moving data | Scrolling costs O(1) and never copies rows. |
| Alternate screen by swapping a pointer | Every operation acts on whichever screen is active without checking which one it is. |
| Separate absolute and viewport carets | The painter needs viewport coordinates and the storage needs absolute ones. Keeping both avoids converting back and forth on every draw, at the cost of keeping them in step. |
| `Grid` as storage and `RenderGrid` as the interpreter | The storage stays simple and reusable for both screens. All escape-sequence logic is in one class. |
