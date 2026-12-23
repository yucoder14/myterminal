# Escape-sequence handling

[← Architecture](../ARCHITECTURE.md)

Bytes from the pty go through two stages:

1. **Tokenizing** (`PtyParser::parse`, `src/parsers/PtyParser.cpp`) splits the byte stream into typed `PtyData` tokens.
2. **Parsing** (the `ParsedAnsi` constructor, `src/parsers/ParsedAnsi.cpp`) breaks the contents of one CSI token into a command and its arguments.

## Tokenizer state machine

```mermaid
stateDiagram-v2
    [*] --> Normal
    Normal --> Normal: control byte → BELL/BACKSPACE/TAB/NEWLINE/CARRIAGE token
    Normal --> Normal: other byte → PRINTABLE token
    Normal --> Esc: 0x1B
    Esc --> Csi: '[' (no intermediate byte yet)
    Esc --> Esc: intermediate byte 0x20–0x2F (appended to pending_escape)
    Esc --> Normal: final byte → ESCAPE token (ansicode = pending_escape + final byte)
    Csi --> Csi: parameter byte (appended to pending_ansi)
    Csi --> Normal: letter or '@' → ANSI token (ansicode = pending_ansi)
```

- The state is two flags, `esc` and `csi`, plus a buffer, `pending_ansi`. All three are private members of `PtyParser`, so `wxTerminal` knows nothing about tokenizing; it only owns an `PtyParser parser`. Because the parser object lasts across reads, an escape sequence split across two `read()` calls is still recognized.
- An escape sequence without `[` may have intermediate bytes (0x20–0x2F, `ESC_INTERMEDIATE_FIRST` to `ESC_INTERMEDIATE_LAST` in `Constants.h`) before its final byte, as in `ESC ( B` (select the ASCII character set, part of `sgr0`). They are collected in `pending_escape`, so the whole sequence becomes one `ESCAPE` token (`ansicode` = `"(B"`) and no byte of it is drawn. An `ESC` clears `pending_escape`.
- `parse(char b)` returns the completed token by value, or `std::nullopt` while a sequence is still in progress. `parse(const std::vector<char> &bytes)` runs every byte through it and returns the completed tokens as a `std::vector<PtyData>`.
- Control bytes (BEL 7, BS 8, TAB 9, LF 10, CR 13) map directly to a `PtyDataType`. They are matched before the `esc` and `csi` states are checked.
- A token is returned only when neither flag is set after the byte, so only complete tokens reach the queue. A control byte arriving inside a sequence is dropped and does not end it.
- The control bytes (`enum class ControlChar : char`, for example `ControlChar::ESCAPE` = 27) and `enum class PtyDataType` are in `include/values/PtyData.h`. Their values are always written qualified, for example `PtyDataType::ANSI`. `PtyParser::parse` switches on `static_cast<ControlChar>(b)`; any byte that is not a listed control byte falls to `default`.

## CSI parser

`RenderGrid::applyAnsi` (`src/layers/RenderGrid.cpp`) constructs a `ParsedAnsi` directly from the token's `ansicode`, which is already a `std::string`, so nothing is copied. The `explicit ParsedAnsi(const std::string &csi)` constructor is the only way to get one, so every field is always set. It uses regular expressions, compiled once as `static const` locals, to fill in its private state, which is read through accessors:

| Accessor | Rule |
|---|---|
| `isPrivate()` | true when the string starts with `?` |
| `isSet()` | true when the string starts with `=` |
| `mode()` | the final letter (`0` if there is none) |
| `args()` | every run of digits, as integers |

The argument defaults also live in `ParsedAnsi`:

| Method | Meaning |
|---|---|
| `arg(index, fallback)` | the argument at `index`, or `fallback` if it is missing |
| `count()` | the first argument as a count, where missing or 0 means 1 |
| `position(index)` | the argument at `index` as a 1-based position, converted to 0-based (missing or 0 means the first row or column) |

## Supported sequences

`RenderGrid::applyAnsi` converts each private mode number to a `PrivateMode` (`include/values/PrivateMode.h`) with a `static_cast` and sends it to `setPrivateMode`/`unsetPrivateMode`; numbers with no enum value fall into `default:` and are ignored. Otherwise it looks up the final letter in `CSI_HANDLERS`, a `std::unordered_map<char, void (Screen::*)(const ParsedAnsi &)>` defined in `include/layers/CsiHandlers.h`, and calls the handler on the active screen: `(active->*handler)(parsed_ansi)`.

Escape sequences without `[` arrive as an `ESCAPE` token whose `ansicode` holds the bytes after `ESC`. `TOKEN_HANDLERS` sends them to `Screen::onEscape`. A one-byte sequence is converted to an `EscapeCommand` (`include/values/EscapeCommand.h`, valued as the byte) and switched on; bytes with no enum value fall into `default:` and are ignored. Longer sequences (character set selection such as `ESC ( B` and `ESC ( 0`, `ESC # 8`) are ignored, as are the keypad modes `ESC =` and `ESC >`.

| Sequence | `Screen` handler | Built on | Effect |
|---|---|---|---|
| `ESC 7`: `EscapeCommand::SAVE_CURSOR` (DECSC) | `onEscape`; `RenderGrid::saveOrRestorePen` | `cursor()` | save the cursor position in the active screen's `saved_row`/`saved_col`, and the pen in `RenderGrid`'s slot for that screen |
| `ESC 8`: `EscapeCommand::RESTORE_CURSOR` (DECRC) | `onEscape`; `RenderGrid::saveOrRestorePen` | `moveCursor()`, `applyPen()` | move the cursor back to the saved position and restore the saved pen (the top left and the default pen if nothing was saved) |
| `ESC D`: `EscapeCommand::INDEX` (IND) | `onEscape` | `lineFeed()` | down one row in the same column; on the bottom row, scroll the screen up |
| `ESC E`: `EscapeCommand::NEXT_LINE` (NEL) | `onEscape` | `carriageReturn()`, `lineFeed()` | to the start of the next row, scrolling on the bottom row |
| `ESC M`: `EscapeCommand::REVERSE_INDEX` (RI) | `onEscape` | `reverseIndex()` | cursor up one row; on the top row, scroll the screen down instead (a blank row appears at the top). `less` uses it to scroll backward. |

Each handler is a non-virtual `Screen` method, written once in `src/layers/Screen.cpp` on top of the virtual primitives, so both screens share it. Argument defaults come from `csi.arg`, `csi.count()` and `csi.position()` (see above). Every move is clamped to the screen by `moveCursor`.

| Sequence | `Screen` handler | Built on | Effect |
|---|---|---|---|
| `CSI n A` / `B` | `cursorUp` / `cursorDown` | `moveCursor(row ∓ n, col)` | cursor up / down n rows |
| `CSI n C` / `D` | `cursorForward` / `cursorBackward` | `moveCursor(row, col ± n)` | cursor right / left n columns |
| `CSI n G` | `cursorToColumn` | `moveCursor(row, n-1)` | cursor to column n |
| `CSI n d` | `cursorToRow` | `moveCursor(n-1, col)` | cursor to row n |
| `CSI r;c H` / `f` | `cursorToPosition` | `moveCursor(r-1, c-1)` | cursor to row r, column c (1-based) |
| `CSI n J` | `eraseDisplay` | `eraseInDisplay(EraseMode(n))` | 0 `TO_END` = cursor to end of screen, 1 `TO_START` = start of screen to cursor, 2 `ALL` = whole screen, 3 `SCROLLBACK` = scrollback |
| `CSI n K` | `eraseLine` | `eraseInLine(EraseMode(n))` | 0 `TO_END` = cursor to end of row, 1 `TO_START` = start of row to cursor, 2 `ALL` = whole row |
| `CSI n P` | `deleteCharacters` | `deleteChars(n)` | delete n characters, shifting the rest of the row left |
| `CSI ?1049 h` / `l` (also `47`, `1047`): `PrivateMode::ALT_SCREEN_SAVE_CURSOR`, `ALT_SCREEN`, `ALT_SCREEN_CLEAR` | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `active` pointer | switch to the alternate screen (cleared, cursor homed, `enterAltScreen`) and back. `1049` also saves the pen in `saved_main_pen` on the way in and restores it on the way out, as xterm's save-cursor does; `47` and `1047` keep the current pen |
| `CSI … m` (SGR) | `RenderGrid::selectGraphicRendition` | `Screen::setPen` | colours (16, 256, RGB) and attributes for the characters that follow; see [feats/colors.md](feats/colors.md) |
| `CSI ?1 h` / `l`: `PrivateMode::APP_CURSOR_KEYS` (DECCKM) | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `app_cursor_keys` | arrow keys and alternate-screen wheel rows are sent as `ESC O A`–`D` instead of `ESC [ A`–`D`; `less` and vim turn it on |

Final byte `m` (SGR, colours and attributes) is also handled in `RenderGrid`, by `selectGraphicRendition`, which updates the pen and copies it to both screens with `Screen::setPen`; see [feats/colors.md](feats/colors.md).

Private modes stay in `RenderGrid` because switching screens is `RenderGrid`'s job, not something a `Screen` can do. `wxTerminal` reads the cursor-key mode through `RenderGrid::appCursorKeys()` when it builds arrow bytes.

Any other final letter is tokenized and parsed but then ignored.

## Adding a sequence

1. Add a non-virtual method to `Screen` that takes `const ParsedAnsi &` and is built on the existing primitives (`moveCursor`, `eraseInLine`, …), reading its arguments through `csi.arg`, `csi.count()` and `csi.position()`.
2. Add one entry mapping the final letter to it in `CSI_HANDLERS`.
3. Only if the effect needs a new screen operation, add a pure virtual primitive to `Screen` and implement it in both `LineBuffer` (in visual coordinates, mapped through the layout) and `Grid`. See [screen-model.md](screen-model.md).

A new private mode is a `PrivateMode` value set to its number, and a `case` in `setPrivateMode`/`unsetPrivateMode`.
