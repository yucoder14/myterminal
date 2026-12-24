# Unicode: UTF-8, wide characters and combining marks

[← Architecture](../../ARCHITECTURE.md)

The shell writes UTF-8, and the terminal shows each character in one or two columns. Characters such as `한`, `日` and most emoji take **two columns**, as in xterm. A **combining mark** (for example U+0301 in `e\u0301`) takes no column of its own; it is attached to the character before it. Typed characters are sent to the shell as UTF-8.

## Output flow

```mermaid
sequenceDiagram
    participant T as Terminal::feed
    participant P as PtyParser
    participant U as Utf8Codec
    participant RG as RenderGrid
    participant S as Screen (LineBuffer or Grid)
    participant W as wxTerminal::render
    T->>P: parse(bytes)
    P->>U: decode(byte), for each byte ≥ 0x80 outside a sequence
    U-->>P: a code point, U+FFFD for bad input, or nothing yet
    P-->>T: PRINTABLE tokens, keycode = code point
    T->>RG: formatRawData
    RG->>S: onPrintable(token)
    S->>U: width(keycode)
    alt width 0
        S->>S: combineChar(mark)
    else width 1 or 2
        S->>S: putChar(c, width)
    end
    W->>T: cellAt(row, col)
    T-->>W: Cell (keycode, width, combining)
    W->>W: draw keycode + marks, 1 or 2 columns wide, skipping SPACER cells
```

## Step by step

1. **Decoding** (`PtyParser::parseByte`, `src/widgets/terminal/core/parsers/PtyParser.cpp`). Outside an escape sequence, a byte above 0x7F (`UTF8_ASCII_LAST`) goes to the parser's `Utf8Codec utf8` member, and a finished code point becomes a `PRINTABLE` token whose `keycode` (`char32_t`) is the code point. An ASCII byte first calls `utf8.abort()`: if a sequence was cut short, that gives U+FFFD (`REPLACEMENT_CHARACTER`), which is emitted before the byte is handled as usual. Escape sequences and control strings are ASCII, so they are tokenized as before.
2. **`Utf8Codec::decode`** (`src/widgets/terminal/core/parsers/Utf8Codec.cpp`) keeps its state (`code`, `smallest`, `remaining`) between calls, so a character split across two `read()`s still decodes. It returns:
   - nothing while a sequence is incomplete;
   - the code point when the last continuation byte arrives;
   - U+FFFD for a stray continuation byte, a byte that is not a lead byte, an overlong form (below `smallest`), a surrogate (`SURROGATE_FIRST`–`SURROGATE_LAST`) or a value above `MAX_CODE_POINT`;
   - U+FFFD for a sequence that is broken by a new lead byte, which then starts a new sequence.

   The masks, tags and ranges are constants in `include/widgets/terminal/core/values/Unicode.h`.
3. **Width** (`Screen::onPrintable`, `src/widgets/terminal/core/layers/Screen.cpp`). `Utf8Codec::width` asks `wcwidth_l` with a UTF-8 `locale_t` that `newlocale` makes once (`UTF8_LOCALE`), so the process's global locale is never changed. ASCII is width 1 without the call. A result of 0 (a combining mark) goes to `combineChar`; 2 (`WIDE_COLUMNS`) gives a wide character; anything else, including -1 for an unknown code point, counts as 1. Width 0 or 2 goes on to `putChar(c, columns)`.
4. **Cells** (`include/widgets/terminal/core/values/Cell.h`). A `Cell` has a `char32_t keycode`, a `CellWidth width` and a `std::u32string combining`. A wide character is stored as two cells: the **lead** (`CellWidth::WIDE`, with the keycode) and a **spacer** to its right (`CellWidth::SPACER`, keycode 0).
5. **Writing on the alternate screen** (`Grid::putChar`, `src/widgets/terminal/core/layers/Grid.cpp`).
   - A pending wrap is taken first, as for any character.
   - A wide character that does not fit (the cursor is in the last column) wraps to the next row first. On a 1-column grid it is stored as narrow.
   - `breakWide` runs on each column the character covers: if a column is either half of an older wide character, both halves of that one become `blankCell()`. So a pair is never left half overwritten.
   - The spacer, then the lead, are written with the pen.
   - If the character ends on the last column, the cursor stays there with the pending wrap set; otherwise it moves right by the width.
6. **Writing on the main screen** (`LineBuffer::putChar`, `src/widgets/terminal/core/layers/LineBuffer.cpp`). The line stores the lead and the spacer at `cursor_offset` and `cursor_offset + 1`, breaking older pairs the same way. Each `Line` keeps a count of its `WIDE` cells (`wide_cells`, maintained by `setCell` and `recountWide`).
7. **Wrapping a line with wide characters** (`LineBuffer::segmentEnd`). A visual row is normally `width` cells long. If its last cell would be the lead of a wide character, the row ends one cell early, and the character starts the next row; the last column stays blank. `segmentBegin(line, segment)` and `segmentOf(line, offset)` walk the segments this way, and every place that used to compute `k * width`, `offset / width` or `offset % width` uses them. A line with `wide_cells == 0` keeps the plain arithmetic, so ASCII output pays nothing. Because wrapping is still worked out at layout time, a resize re-wraps wide characters correctly.
8. **Combining marks** (`combineChar` on both screens). The mark is appended to the cell before the cursor, or to the cursor's cell while a wrap is pending (the character just written in the last column). If that cell is a spacer, the mark goes to the lead on its left. A cell holds at most `MAX_COMBINING_MARKS` (8) marks; more are dropped, so a long run of marks cannot grow one cell without limit. At column 0 with no wrap pending there is no cell before the cursor, and the mark is dropped.
9. **Editing next to wide characters.** Range edits break the pairs at their edges before they change cells:
   - `clearRow` (used by `EL`, `ED` and `ECH`), and `LineBuffer::blankRange`: the first and last cells of the range;
   - `deleteChars` (`DCH`): the cursor cell and the last deleted cell;
   - `insertChars` (`ICH`): the cursor cell, and the cell that will be pushed into the last column;
   - `Grid::resize`: a lead cut off at the new right edge is cleared.
10. **Reading.** `cellAt` and `cellAtRow` return null only for a cell that is keycode 0, default style, `NARROW` and has no marks, so spacers are returned. The cursor column counts both cells of a wide character, so `CSI 6 n` after `한a` on an empty row replies `ESC [ 1 ; 4 R`.
11. **Drawing** (`wxTerminal::render`, `src/widgets/terminal/wxTerminal.cpp`). Spacer cells are skipped. A `WIDE` cell fills its background and draws underline and strikethrough over `WIDE_COLUMNS * font_width`. `wxTerminal::glyph` builds the text, the keycode followed by its marks, as a `wxString`, and CoreText picks a fallback font for characters the terminal font lacks (CJK, emoji). The cursor rectangle is two columns wide over a `WIDE` cell.

## Input

`wxTerminal::type` (called from `processKeyPress`) passes `event.GetUnicodeKey()` whole to `Terminal::typeText(char32_t)`, which returns the view to the bottom and returns `Utf8Codec::encode(c)`: 1 to 4 bytes of UTF-8, with surrogates and values above U+10FFFF replaced by U+FFFD. Characters composed by an input method (Korean, accented letters) arrive the same way, one `wxEVT_CHAR` per character.

## State

| Where | State |
|---|---|
| `PtyParser::utf8` (`Utf8Codec`) | the code point decoded so far, the smallest valid value for its length, and how many continuation bytes are missing |
| `Cell` | `keycode`, `width` (`NARROW`, `WIDE`, `SPACER`), `combining` |
| `LineBuffer::Line` | `cells` and `wide_cells`, the number of `WIDE` cells, which selects the fast path |

## Verification

The Lean model of `Grid` (`verification/Verification/Grid.lean`) has the same `CellWidth`, `combining`, `breakWide`, `putChar c w` and `combineChar`, and `check.py` sends random wide characters (Hangul, width 2) and combining marks (U+0300–U+036F) through both the model and the C++ `Grid`. See [../verification.md](../verification.md).

## Limits

See [../known-issues.md](../known-issues.md): widths come from macOS `wcwidth_l`, so emoji sequences joined with U+200D and some newer emoji can be measured wrong; a wide character on a 1-column window is shown narrow; only 8 combining marks are kept per cell.
