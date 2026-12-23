# Known gaps and sharp edges

[← Architecture](../ARCHITECTURE.md)

Things that are part of the current wiring and that anyone changing the code should know about.

## Input and output

- **The return value of `write()` is not checked** in `processKeyPress`, so a partial or failed write to the pty is silently dropped.

## Screen model

- **The history is never trimmed.** `LineBuffer` keeps every line for the life of the window. Scrolling back works with the mouse wheel or trackpad only; there is no scrollbar or key binding.
- **The alternate screen is resized by truncating.** Rows and columns that no longer fit are dropped. Full-screen programs redraw on `SIGWINCH`, so this is usually invisible.
- **A cursor row can briefly disappear.** If an erase shortens a line so that the cursor sits on a now-empty wrapped row, moving the cursor away removes that row, and the rows below shift up by one.
- **Characters are single bytes** (`char keycode`), so UTF-8 multi-byte characters are drawn one byte at a time.

## Escape sequences

- **Reverse index (`ESC M`) on the main screen's top row does nothing.** On the alternate screen it scrolls the grid down, which is what `less` needs. On the main screen it would mean pushing the bottom row out of a screen that is laid out from the bottom, so it is left out; elsewhere on the main screen it moves the cursor up one row.

- **CSI coverage is partial.** Insert characters (`@`), scroll regions (`r`), insert and delete lines (`L`, `M`), and saving and restoring the cursor with `CSI s`/`u` are not handled (`ESC 7`/`ESC 8` are). They are tokenized correctly but then ignored. See [ansi-handling.md](ansi-handling.md) for what is supported.
- **Character sets, the keypad mode and reset are ignored.** `ESC ( 0` (line-drawing characters) is parsed but not applied, so box-drawing shows as plain letters such as `q` and `x`. `ESC =`/`ESC >` and the full reset `ESC c` are ignored. OSC sequences (`ESC ]`, such as window titles) are not recognized by the tokenizer.

## Colors

- **SGR limits.** The colon form of extended colours (`38:2::r:g:b`) is not parsed, and `ParsedAnsi` drops empty parameters, so `CSI ;31 m` reads as `CSI 31 m`. Bold does not brighten colours 0–7. See [feats/colors.md](feats/colors.md).
- **Background colour on the main screen is partial.** A line brought in by `lineFeed` keeps the default background, and coloured blanks past the text belong to the line, so they reflow with it on resize.

## Rendering

- **`render` creates a `wxGraphicsContext`** but draws through the `wxPaintDC`. The context is used only as a non-null check and then deleted.
- **The `wxCaret *caret` member is unused.** The cursor is a rectangle drawn by hand.
