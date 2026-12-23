# Known gaps and sharp edges

[← Architecture](../ARCHITECTURE.md)

Things that are part of the current wiring and that anyone changing the code should know about.

## Input and output

- **The return value of `write()` is not checked** in `processKeyPress`, so a partial or failed write to the pty is silently dropped.

## Screen model

- **The user cannot scroll back.** `LineBuffer` keeps the whole history, but the viewport is always the bottom of the buffer, and there is no scrollbar or key binding to move it. The history is never trimmed either.
- **The alternate screen is resized by truncating.** Rows and columns that no longer fit are dropped. Full-screen programs redraw on `SIGWINCH`, so this is usually invisible.
- **A cursor row can briefly disappear.** If an erase shortens a line so that the cursor sits on a now-empty wrapped row, moving the cursor away removes that row, and the rows below shift up by one.
- **Characters are single bytes** (`char keycode`), so UTF-8 multi-byte characters are drawn one byte at a time.

## Escape sequences

- **CSI coverage is partial.** SGR (`m`, colors and attributes), insert characters (`@`), scroll regions (`r`), insert and delete lines (`L`, `M`), and saving and restoring the cursor (`s`/`u`, `ESC 7`/`ESC 8`) are not handled. They are tokenized correctly but then ignored. See [ansi-handling.md](ansi-handling.md) for what is supported.

## Rendering

- **`render` creates a `wxGraphicsContext`** but draws through the `wxPaintDC`. The context is used only as a non-null check and then deleted.
- **The `wxCaret *caret` member is unused.** The cursor is a rectangle drawn by hand.
