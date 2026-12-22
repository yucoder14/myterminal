# Screen model (`GRID` namespace)

[← Architecture](../ARCHITECTURE.md)

Declared in `include/backend.h`. `Grid` is defined in `src/grid.cpp`, and `RenderGrid` in `src/renderGrid.cpp` and `src/ansiRenderGrid.cpp`.

## `Cell`

`{ char keycode; bool lineBreak; }`

- A `keycode` of `'\0'` means the cell is empty.
- `lineBreak` marks the cell where a soft wrap happened.

## `Grid`: storage and scrollback

- `vector<vector<Cell>> grid` grows downward without limit. **The scrollback and the visible screen are one buffer.**
- `rowTop` is the index of the first visible row. The visible screen is rows `rowTop … rowTop + height − 1`.
- `caretX` and `caretY` are absolute coordinates in the buffer, so `caretY` includes the scrollback.
- The class exposes small primitives: get and set a cell, clear a cell, move or increment the caret, add a line, resize. It has no terminal semantics of its own.

### How scrolling works

When a newline moves `caretY` past the last row, `RenderGrid::SetNewline` calls `Grid::AddNewLine(true)`. That appends an empty row and adds one to `rowTop`. The viewport caret stays clamped to the bottom row. No data is copied.

## `RenderGrid`: viewport and interpreter

- It owns two `Grid`s, `mainGrid` and `altGrid`, and a pointer `renderGrid` to whichever one is active.
- It keeps a second caret, `renderCaretX` and `renderCaretY`, in **viewport coordinates** (0 … height−1). The painter uses this one, and `Grid` keeps the absolute one.
- It is the only place that understands terminal semantics: the control characters, wrapping, scrolling and the CSI commands.
- `renderCaretXPrev` and `renderCaretYPrev` save the caret while the alternate screen is active.

### Two coordinate systems

| Coordinates | Owner | Range | Used by |
|---|---|---|---|
| Absolute | `Grid::caretX/caretY` | the whole buffer, scrollback included | writing cells |
| Viewport | `RenderGrid::renderCaretX/Y` | 0 … visible height − 1 | painting the cursor, ANSI arithmetic |

They relate by `absoluteRow = viewportRow + rowTop`. **Every operation that moves the caret has to update both.**

### Alternate screen

`CSI ?1049h` saves the viewport caret and points `renderGrid` at `altGrid`. `CSI ?1049l` points it back at `mainGrid` and restores the caret. Full-screen programs such as vim, less and top draw on `altGrid`, so the main screen and its scrollback come back exactly as they were when the program exits.

## Design choices

| Choice | Why |
|---|---|
| A 2-D `vector` that only grows | Scrolling is easy: append a row and move `rowTop`. The history is kept, so the screen can be redrawn after a resize or a font change (see `notes.md`, "Scrolling" and "Data Structure Ideas"). |
| An offset (`rowTop`) instead of moving data | Scrolling costs O(1) and never copies rows. |
| Alternate screen by swapping a pointer | Every operation acts on whichever screen is active without checking which one it is. |
| Separate absolute and viewport carets | The painter needs viewport coordinates and the storage needs absolute ones. Keeping both avoids converting back and forth on every draw, at the cost of keeping them in step. |
| `Grid` as storage and `RenderGrid` as the interpreter | The storage stays simple and reusable for both screens. All escape-sequence logic is in one class. |
