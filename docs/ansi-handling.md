# Escape-sequence handling

[← Architecture](../ARCHITECTURE.md)

Bytes from the pty go through two stages:

1. **Tokenizing** (`PtyParser::parse`, `src/widgets/terminal/core/parsers/PtyParser.cpp`) splits the byte stream into typed `PtyData` tokens.
2. **Parsing** (the `ParsedAnsi` constructor, `src/widgets/terminal/core/parsers/ParsedAnsi.cpp`) breaks the contents of one CSI token into a command and its arguments.

## Tokenizer state machine

```mermaid
stateDiagram-v2
    [*] --> Normal
    Normal --> Normal: control byte → BELL/BACKSPACE/TAB/NEWLINE/CARRIAGE token
    Normal --> Normal: other ASCII byte → PRINTABLE token
    Normal --> Normal: byte ≥ 0x80 → UTF-8 decoder, PRINTABLE token when a code point is complete
    Normal --> Esc: 0x1B
    Esc --> Csi: '[' (no intermediate byte yet)
    Esc --> String: 'P', ']', 'X', '^' or '_' (no intermediate byte yet)
    String --> String: any other byte (dropped)
    String --> Normal: BEL
    String --> Esc: 0x1B (so ESC \ ends the string)
    Esc --> Esc: intermediate byte 0x20–0x2F (appended to pending_escape)
    Esc --> Normal: final byte → ESCAPE token (ansicode = pending_escape + final byte)
    Csi --> Csi: parameter byte (appended to pending_ansi)
    Csi --> Normal: final byte 0x40–0x7E → ANSI token (ansicode = pending_ansi)
```

- The state is three flags, `esc`, `csi` and `in_string`, plus the buffers `pending_ansi` and `pending_escape`. All are private members of `PtyParser`, so `wxTerminal` knows nothing about tokenizing; it only owns an `PtyParser parser`. Because the parser object lasts across reads, an escape sequence split across two `read()` calls is still recognized.
- An escape sequence without `[` may have intermediate bytes (0x20–0x2F, `INTERMEDIATE_FIRST` to `INTERMEDIATE_LAST` in `include/widgets/terminal/core/values/Tokens.h`) before its final byte, as in `ESC ( B` (select the ASCII character set, part of `sgr0`). They are collected in `pending_escape`, so the whole sequence becomes one `ESCAPE` token (`ansicode` = `"(B"`) and no byte of it is drawn. An `ESC` clears `pending_escape`.
- A CSI sequence ends at its final byte, any byte from 0x40 to 0x7E (`CSI_FINAL_FIRST` to `CSI_FINAL_LAST`), so letters, `@`, `` ` ``, `{`, `|` and `~` all end it.
- **Control strings are dropped.** `ESC P` (DCS), `ESC ]` (OSC, such as a window title), `ESC X` (SOS), `ESC ^` (PM) and `ESC _` (APC) open a string. The five introducers are `enum class StringIntroducer : char` (`include/widgets/terminal/core/values/Tokens.h`), tested by the private `PtyParser::startsString`. Inside a string (`in_string`) every byte is dropped until BEL or `ESC`; an `ESC` ends the string and starts an escape sequence, so the terminator `ESC \` becomes an `ESCAPE` token with `ansicode` `"\"` (one backslash), which `onEscape` ignores. No token is made from the string, so its payload is never drawn: vim's `ESC P zz ESC \` used to print `zz`.
- `parse(const std::vector<char> &bytes)` is the only public method. It runs every byte through the private `parseByte(char, tokens)`, which appends any completed token, and returns them as a `std::vector<PtyData>`.
- **UTF-8.** Outside an escape sequence, a byte above 0x7F goes to the private `Utf8Codec utf8` member, and a completed code point becomes a `PRINTABLE` token whose `keycode` (`char32_t`) is the code point. Invalid input gives U+FFFD, and an ASCII byte that cuts a sequence short first emits U+FFFD. The decoder keeps its state across reads, like the escape state. See [feats/unicode.md](feats/unicode.md).
- Control bytes (BEL 7, BS 8, TAB 9, LF 10, CR 13) map directly to a `PtyDataType`. They are matched before the `esc` and `csi` states are checked.
- A token is returned only when no flag is set after the byte, so only complete tokens reach the queue. A control byte arriving inside a sequence is dropped and does not end it.
- The control bytes (`enum class ControlChar : char`, for example `ControlChar::ESCAPE` = 27) and `enum class PtyDataType` are in `include/widgets/terminal/core/values/Tokens.h`. Their values are always written qualified, for example `PtyDataType::ANSI`. `PtyParser::parse` switches on `static_cast<ControlChar>(b)`; any byte that is not a listed control byte falls to `default`.

## CSI parser

`RenderGrid::applyAnsi` (`src/widgets/terminal/core/layers/RenderGrid.cpp`) constructs a `ParsedAnsi` directly from the token's `ansicode`, which is already a `std::string`, so nothing is copied. The `explicit ParsedAnsi(const std::string &csi)` constructor is the only way to get one, so every field is always set. It uses regular expressions, compiled once as `static const` locals, to fill in its private state, which is read through accessors:

| Accessor | Rule |
|---|---|
| `isPrivate()` | true when the string starts with `?` |
| `hasPrefix()` | true when the string starts with a parameter prefix byte, `<`, `=`, `>` or `?` (0x3C–0x3F, `CSI_PREFIX_FIRST` to `CSI_PREFIX_LAST`) |
| `prefix()` | that prefix byte, or `0` |
| `hasIntermediate()` | true when the string holds an intermediate byte (0x20–0x2F, `INTERMEDIATE_FIRST` to `INTERMEDIATE_LAST`), as in `CSI 2 SP q` or `CSI $ r` |
| `mode()` | the final byte (`0` for an empty string) |
| `args()` | every run of digits, as integers |

The argument defaults also live in `ParsedAnsi`:

| Method | Meaning |
|---|---|
| `arg(index, fallback)` | the argument at `index`, or `fallback` if it is missing |
| `count()` | the first argument as a count, where missing or 0 means 1 |
| `position(index)` | the argument at `index` as a 1-based position, converted to 0-based (missing or 0 means the first row or column) |

## Supported sequences

`RenderGrid::applyAnsi` converts each private mode number to a `PrivateMode` (`include/widgets/terminal/core/values/Commands.h`) with a `static_cast` and sends it to `setPrivateMode`/`unsetPrivateMode`; numbers with no enum value fall into `default:` and are ignored. Otherwise it looks up the final byte in `CSI_HANDLERS`, a `std::unordered_map<char, void (Screen::*)(const ParsedAnsi &)>` defined in `include/widgets/terminal/core/layers/Handlers.h`, and calls the handler on the active screen: `(active->*handler)(parsed_ansi)`.

Escape sequences without `[` arrive as an `ESCAPE` token whose `ansicode` holds the bytes after `ESC`. `TOKEN_HANDLERS` sends them to `Screen::onEscape`. A one-byte sequence is converted to an `EscapeCommand` (`include/widgets/terminal/core/values/Commands.h`, valued as the byte) and switched on; bytes with no enum value fall into `default:` and are ignored. Longer sequences (character set selection such as `ESC ( B` and `ESC ( 0`, `ESC # 8`) are ignored, as are the keypad modes `ESC =` and `ESC >`.

| Sequence | `Screen` handler | Built on | Effect |
|---|---|---|---|
| `ESC 7`: `EscapeCommand::SAVE_CURSOR` (DECSC) | `onEscape`; `RenderGrid::saveOrRestorePen` | `cursor()` | save the cursor position in the active screen's `saved_row`/`saved_col`, and the pen in the `Pen`'s slot for that screen (`Pen::save`) |
| `ESC 8`: `EscapeCommand::RESTORE_CURSOR` (DECRC) | `onEscape`; `RenderGrid::saveOrRestorePen` | `moveCursor()`, `applyPen()` | move the cursor back to the saved position and restore the saved pen (the top left and the default pen if nothing was saved) |
| `ESC D`: `EscapeCommand::INDEX` (IND) | `onEscape` | `lineFeed()` | down one row in the same column; on the bottom row, scroll the screen up |
| `ESC E`: `EscapeCommand::NEXT_LINE` (NEL) | `onEscape` | `carriageReturn()`, `lineFeed()` | to the start of the next row, scrolling on the bottom row |
| `ESC M`: `EscapeCommand::REVERSE_INDEX` (RI) | `onEscape` | `reverseIndex()` | cursor up one row; on the top row, scroll the screen down instead (a blank row appears at the top). `less` uses it to scroll backward. |

Each handler is a non-virtual `Screen` method, written once in `src/widgets/terminal/core/layers/Screen.cpp` on top of the virtual primitives, so both screens share it. Argument defaults come from `csi.arg`, `csi.count()` and `csi.position()` (see above). Every move is clamped to the screen by `moveCursor`.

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
| `CSI n @` | `insertCharacters` | `insertChars(n)` | insert n blanks at the cursor, shifting the rest of the row right; cells pushed past the right edge are lost |
| `CSI n X` | `eraseCharacters` | `eraseChars(n)` | blank n cells from the cursor without shifting |
| `CSI t;b r` (DECSTBM) | `setMargins` | `setScrollRegion(t-1, b-1)` | set the scroll region to rows t–b (default: the whole screen) and home the cursor; a region of fewer than two rows is ignored. Alternate screen only; on the main screen it only homes the cursor |
| `CSI n L` / `M` | `insertLines` / `deleteLines` | `insertRows(n)` / `deleteRows(n)` | insert / delete n rows at the cursor row, inside the scroll region only; rows move within the region, and the cursor goes to column 0. Alternate screen only |
| `CSI n S` / `T` | `scrollContentUp` / `scrollContentDown` | `scrollRegionUp(n)` / `scrollRegionDown(n)` | scroll the region up / down n rows without moving the cursor. Alternate screen only |
| `CSI 6 n` / `CSI 5 n` (DSR) | `RenderGrid::reportStatus` | `replies` | queue the cursor position report `ESC [ row ; col R` (1-based) / the status report `ESC [ 0 n` |
| `CSI c` / `CSI > c` (DA) | `RenderGrid::reportAttributes` | `replies` | queue `ESC [ ? 1 ; 2 c` (a VT100 with advanced video) / `ESC [ > 0 ; 10 ; 0 c` |
| `CSI ?25 h` / `l`: `PrivateMode::SHOW_CURSOR` (DECTCEM) | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `cursor_visible` | show / hide the cursor |
| `CSI ?1000`, `?1002`, `?1003 h` / `l`: `PrivateMode::MOUSE_PRESS`, `MOUSE_DRAG`, `MOUSE_MOTION` | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `mouse_tracking` (`MouseTracking`) | report mouse presses and releases / also drags / also all motion; any `l` turns reporting off. See [feats/vim.md](feats/vim.md) |
| `CSI ?1006 h` / `l`: `PrivateMode::MOUSE_SGR` | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `mouse_sgr` | send mouse reports as `ESC [ < b ; x ; y M`/`m` instead of the legacy bytes |
| `CSI ?1004 h` / `l`: `PrivateMode::FOCUS_EVENTS` | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `focus_events` | send `ESC [ I` / `ESC [ O` when the window gains / loses focus |
| `CSI ?1049 h` / `l` (also `47`, `1047`): `PrivateMode::ALT_SCREEN_SAVE_CURSOR`, `ALT_SCREEN`, `ALT_SCREEN_CLEAR` | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `active` pointer | switch to the alternate screen (cleared, cursor homed, `enterAltScreen`) and back. `1049` also saves the pen in its main slot (`Pen::save(PenSlot::MAIN)`) on the way in and restores it on the way out, as xterm's save-cursor does; `47` and `1047` keep the current pen |
| `CSI … m` (SGR) | `Pen::selectGraphicRendition`, then `RenderGrid::applyPen` | `Screen::setPen` | colours (16, 256, RGB) and attributes for the characters that follow; see [feats/colors.md](feats/colors.md) |
| `CSI ?1 h` / `l`: `PrivateMode::APP_CURSOR_KEYS` (DECCKM) | `RenderGrid::setPrivateMode` / `unsetPrivateMode` | `app_cursor_keys` | arrow keys and alternate-screen wheel rows are sent as `ESC O A`–`D` instead of `ESC [ A`–`D`; `less` and vim turn it on |

`applyAnsi` checks, in order: private modes (`?`); sequences with an intermediate byte, which are ignored (without this `CSI $ r` would set the margins); requests (`answerRequest`: final `n` without a prefix, final `c` with no prefix or `>`), which queue a reply; and any other prefixed sequence (`<`, `=` or `>`, such as vim's `CSI > 4 ; m`, xterm's modifyOtherKeys), which is ignored. These are not the commands their final byte would otherwise name: without this check `CSI > 4 ; m` would read as SGR 4 and turn underline on.

Final byte `m` (SGR, colours and attributes) is also handled in `RenderGrid`: `pen.selectGraphicRendition` updates its `Pen`, and `applyPen` copies the style to both screens with `Screen::setPen`; see [feats/colors.md](feats/colors.md).

Private modes stay in `RenderGrid` because switching screens is `RenderGrid`'s job, not something a `Screen` can do. `wxTerminal` reads the modes through `appCursorKeys()`, `cursorVisible()`, `mouseTracking()`, `mouseSgr()` and `focusEvents()`.

Replies to requests are appended to `RenderGrid::replies`, a `std::string`. `Terminal::feed` takes them with `takeReplies()` right after `formatRawData` and returns them, and `wxTerminal::OnReadWaiting` writes them to the pty, so they reach the program as if typed. The reply strings and final bytes are in `include/widgets/terminal/core/values/Reports.h` (`STATUS_OK_REPLY`, `PRIMARY_ATTRIBUTES_REPLY`, `SECONDARY_ATTRIBUTES_REPLY`, `CURSOR_REPORT_FINAL`, …); the report numbers are `enum class DeviceReport` (`include/widgets/terminal/core/values/Reports.h`).

Any other final byte is tokenized and parsed but then ignored.

## Adding a sequence

1. Add a non-virtual method to `Screen` that takes `const ParsedAnsi &` and is built on the existing primitives (`moveCursor`, `eraseInLine`, …), reading its arguments through `csi.arg`, `csi.count()` and `csi.position()`.
2. Add one entry mapping the final byte to it in `CSI_HANDLERS`.
3. Only if the effect needs a new screen operation, add a pure virtual primitive to `Screen` and implement it in both `LineBuffer` (in visual coordinates, mapped through the layout) and `Grid`. See [screen-model.md](screen-model.md).

A new private mode is a `PrivateMode` value set to its number, and a `case` in `setPrivateMode`/`unsetPrivateMode`.
