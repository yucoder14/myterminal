# Colors and highlights

[← Architecture](../../ARCHITECTURE.md)

Programs set colors and highlights with SGR, `CSI … m` ("select graphic rendition"). Each code changes the **pen**: the style that the next characters are written with. Every cell stores the style it was written with, and `render` draws it. Supported:
- **Colors:** the 16 basic and bright colors, the 256-color palette (`38;5;n`, `48;5;n`) and 24-bit RGB (`38;2;r;g;b`, `48;2;r;g;b`).
- **Attributes:** bold, dim, italic, underline, inverse, hidden and strikethrough. Blink is accepted and ignored.
- **Background color erase:** erased cells take the pen's background, as `TERM=xterm-256color` promises.

## Event flow

```mermaid
sequenceDiagram
    participant SH as shell / program
    participant P as PtyParser
    participant RG as RenderGrid
    participant S as Screen (LineBuffer or Grid)
    participant T as wxTerminal
    SH->>P: ESC [ 1 #59; 3 1 m
    P->>RG: ANSI token "1#59;31m"
    RG->>RG: applyAnsi: mode 'm' → pen.selectGraphicRendition (Pen)
    RG->>S: setPen(pen) on both screens
    SH->>P: text
    P->>RG: PRINTABLE tokens
    RG->>S: onPrintable → putChar writes the character with getPen()
    SH->>P: ESC [ K
    RG->>S: eraseInLine fills with blankCell() (pen background only)
    T->>S: render: cellAt(row, col)
    T->>T: colour() resolves Color → wxColour, draw background, glyph, lines
```

## Step by step

1. **Tokenizing.** `PtyParser` turns `ESC [ … m` into one `ANSI` token, like every CSI sequence (see [ansi-handling.md](../ansi-handling.md)).
2. **Updating the pen** (`Pen::selectGraphicRendition`, `src/widgets/terminal/core/layers/Pen.cpp`). `RenderGrid` has a `Pen` member, `pen`, which owns the current style and the saved ones. `RenderGrid::applyAnsi` sends final byte `m` to it instead of to `CSI_HANDLERS`, unless the sequence has a parameter prefix (`ParsedAnsi::hasPrefix`): vim sends `CSI > 4 ; 2 m` and `CSI > 4 ; m` (xterm's modifyOtherKeys), which are not SGR and are ignored. Sending final byte `m` here, because the pen is terminal-wide state, like the private modes. It walks `csi.args()`:
   - **No arguments** is a reset.
   - **30–37 / 40–47** set the foreground / background to palette index 0–7. **90–97 / 100–107** set index 8–15. The bounds are named constants in `include/widgets/terminal/core/values/Color.h`.
   - **38 / 48** read a `ColorFormat` (`include/widgets/terminal/core/values/Color.h`) through `readExtendedColor`: `5;n` gives palette index `n`, `2;r;g;b` gives RGB. The arguments it uses are skipped.
   - **Every other code** goes through a `switch` on `SgrCode` (`include/widgets/terminal/core/values/Cell.h`, valued as the SGR number). Unknown codes fall into `default:`.

   `RenderGrid::applyAnsi` then calls `applyPen()`, which runs `setPen(pen.style())` on both `main_screen` and `alt_screen`, so the two screens never disagree.

   **Saving and restoring.** The pen is part of the saved cursor, as in xterm:
   - `ESC 7` stores it in the active screen's slot (`pen.save(activeSlot())`, where `PenSlot` (`include/widgets/terminal/core/layers/Pen.h`) is `MAIN` or `ALT`), and `ESC 8` puts it back (`pen.restore(activeSlot())`, then `applyPen()`). `RenderGrid::applyToken` does this in `saveOrRestorePen` before the token reaches `Screen::onEscape`, which saves and restores the position.
   - `CSI ?1049 h` saves the pen into the `MAIN` slot before switching, and `CSI ?1049 l` restores it after switching back. So when vim exits, the main screen returns to the pen it had before vim started.
   - `?47` and `?1047` switch screens without saving, so the pen carries over.
3. **Writing** (`putChar` in `src/widgets/terminal/core/layers/Grid.cpp` and `src/widgets/terminal/core/layers/LineBuffer.cpp`). A character is stored with the pen as its style (both cells of a wide character).
4. **Erasing** (background color erase). `Screen::blankCell()` is a cell with keycode 0 whose style keeps only the pen's background.
   - **`Grid`:** `clearRow` (and so `eraseChars`), the blanks `deleteChars` and `insertChars` insert, and the rows `shiftUp`/`shiftDown` bring in (scrolling, insert and delete lines) all use it.
   - **`LineBuffer`, default background:** erases truncate the line as before.
   - **`LineBuffer`, coloured background:**
     - `blankRange` extends the line to the end of the range and fills it;
     - `eraseInLine` fills instead of truncating;
     - `eraseInDisplay` `TO_END` fills to the end of the cursor's row and appends coloured rows down to the bottom of the screen;
     - `ALL` appends `height` coloured rows.
5. **Reading.** `cellAt` returns null only for a cell that is keycode 0 *and* has the default style (and is `NARROW` with no combining marks), so coloured blanks are drawn.
6. **Drawing** (`wxTerminal::render`, `src/widgets/terminal/wxTerminal.cpp`), for each non-null cell:
   - **Colours:** resolve the foreground and background with `colour()`; `DEFAULT` gives `default_foreground` / `default_background` from `Setting`.
   - **Inverse** swaps the two colours.
   - **Dim** blends the foreground halfway to the background.
   - **Background:** filled as a rectangle when it isn't the default, or when the cell is inverse.
   - **Glyph:** drawn with `fontFor(bold, italic)` (one of four fonts built in `setFont`), unless the cell is empty or `hidden`.
   - **Underline and strikethrough** are lines at 90% and 50% of the cell height.

## Color resolution (`wxTerminal::colour`)

| `Color` | Drawn as |
|---|---|
| `DEFAULT` | `Setting::foreground` (white) or `Setting::background` (black) |
| `INDEXED` 0–15 | `ANSI_PALETTE` (`include/widgets/terminal/core/values/Color.h`), the xterm colours |
| `INDEXED` 16–231 | the 6×6×6 cube: index − 16 = 36·r + 6·g + b, each level 0, 95, 135, 175, 215 or 255 |
| `INDEXED` 232–255 | greys, 8 + 10·(index − 232) |
| `RGB` | as given |

## State

| Member | Owner | Meaning |
|---|---|---|
| `pen` | `RenderGrid` | A `Pen` (`include/widgets/terminal/core/layers/Pen.h`); its `current` style, read through `style()`, is what SGR has built up and the source of truth |
| `pen` | `Screen` (private) | A copy set by `setPen`, read through `getPen()` and `blankCell()` |
| `saved_main`, `saved_alt` | `Pen` (private) | The style saved by `ESC 7` on each screen, chosen by `PenSlot` (`RenderGrid::activeSlot()` picks the active one); `CSI ?1049 h` saves into `MAIN` and `CSI ?1049 l` restores from it |
| `style` | `Cell` | How this cell is drawn: `Color foreground`, `Color background` and seven attribute flags (`include/widgets/terminal/core/values/Cell.h`) |
| `default_foreground`, `default_background` | `wxTerminal` | The `Setting` colours used for `DEFAULT`, set in `setColors` |
| `regular_font`, `bold_font`, `italic_font`, `bold_italic_font` | `wxTerminal` | Built in `setFont`, chosen by `fontFor` |

## Verification

`Grid`'s pen and background color erase are in the Lean model (`Cell.style`, `Grid.pen`, `Grid.blankCell`, `Op.pen`; see [verification.md](../verification.md)), and the cross-check compares every cell's style with the C++. SGR parsing itself (`selectGraphicRendition`) is not modelled.

## Limits

- The colon form of extended colours (`38:2::r:g:b`) is not parsed, and `ParsedAnsi` drops empty parameters (`;;`).
- On the main screen, a line brought in by `lineFeed` keeps the default background. Coloured blanks past the text belong to the line, so they reflow with it on resize.
- Bold is drawn with a bold font only; it does not also brighten colours 0–7.

See [known-issues.md](../known-issues.md).
