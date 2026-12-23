# Known gaps and sharp edges

[← Architecture](../ARCHITECTURE.md)

Things that are part of the current wiring and that anyone changing the code should know about.

## Input and output

- **Tokenizer state is reset on every read.** `esc`, `csi` and `tmp` are locals in `Terminal::readFromPty`, so an escape sequence split across two `read()` calls is lost or garbled. They should become `Terminal` members.
- **`processKeyPress` uses a fixed `char out[10]`** with `std::strncpy`. It was flagged as an overflow risk and should become a `std::string` or `std::vector<char>`.
- **`spawnShell` calls `execvp` with an empty `argv`** (no `argv[0]`). The return value of `write()` is not checked.
- **The 1 ms timer** keeps the process awake. An event-driven read (a `wxSocket` wrapper around the fd, or a dedicated reader thread that posts events) would remove the polling.

## Screen model

- **Resizing does not preserve content.** `resizeRenderGrid` calls `Grid::resizeGrid(rows, cols)`, which `vector::resize`s the outer vector to `rows`. That cuts off the scrollback and ignores `row_top`. Existing rows keep their old width, because only newly added rows get `cols` cells. There is no reflow, and nothing calls `Refresh()` after a resize. (A `TODO: Implement this` note sat next to this code before the comments were removed.)
- **Caret bookkeeping is duplicated.**
  - `setTab` updates only the absolute caret, not `render_caret_x`.
  - `setBackspace` and the `C` handler do not clamp.
  - `deleteCharacters` uses the viewport row without adding `row_top`, and still prints debug output with `std::cout`.
- **Characters are single bytes** (`char keycode`), so UTF-8 multi-byte characters are drawn one byte at a time.

## Escape sequences

- **CSI coverage is minimal.** `A`, `B` and `D` (cursor up, down, left), SGR (`m`, colors and attributes), scroll regions and others are not handled. They are tokenized correctly but then ignored.

## Rendering

- **`render` creates a `wxGraphicsContext`** but draws through the `wxPaintDC`. The context is used only as a non-null check and then deleted.
- **The `wxCaret *caret` member is unused.** The cursor is a rectangle drawn by hand.
