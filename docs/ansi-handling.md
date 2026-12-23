# Escape-sequence handling

[← Architecture](../ARCHITECTURE.md)

Bytes from the pty go through two stages:

1. **Tokenizing** (`getPtyData`, `src/PtyData.cpp`) splits the byte stream into typed `PtyData` tokens.
2. **Parsing** (`parseAnsiString`, `src/ParsedAnsi.cpp`) breaks the contents of one CSI token into a command and its arguments.

## Tokenizer state machine

```mermaid
stateDiagram-v2
    [*] --> Normal
    Normal --> Normal: control byte → BELL/BACKSPACE/TAB/NEWLINE/CARRIAGE token
    Normal --> Normal: other byte → PRINTABLE token
    Normal --> Esc: 0x1B
    Esc --> Csi: '['
    Esc --> Normal: other byte → ESCAPE token
    Csi --> Csi: parameter byte (appended to pending_ansi)
    Csi --> Normal: letter or '@' → ANSI token (ansicode = pending_ansi)
```

- The state is two flags, `esc` and `csi`, plus a buffer, `pending_ansi`. All three are `Terminal` members, passed to `getPtyData` by reference. Because they last across calls, an escape sequence split across two `read()` calls is still recognized.
- Control bytes (BEL 7, BS 8, TAB 9, LF 10, CR 13) map directly to a `PtyDataType`. They are matched before the `esc` and `csi` states are checked.
- `Terminal::tokenizeBytes` pushes a token onto the queue only when neither flag is set, so only complete tokens are queued.
- The byte constants (`BELL_CHAR`, `ESCAPE_CHAR`, and so on) and `enum class PtyDataType` are in `include/PtyData.h`. Its values are always written qualified, for example `PtyDataType::ANSI`.

## CSI parser

`RenderGrid::setAnsi` (`src/RenderGrid.cpp`) turns the token's bytes into a string and passes it to `parseAnsiString`. That function uses regular expressions to fill in a `ParsedAnsi`:

| Field | Rule |
|---|---|
| `private_mode` | set when the string starts with `?` |
| `set_mode` | set when the string starts with `=` |
| `mode` | the final letter |
| `args` | every run of digits, as integers |

## Supported sequences

`setAnsi` dispatches on `mode` with a `switch`:

| Sequence | Handler | Effect |
|---|---|---|
| `CSI n C` | inline | move the caret right n columns (default 1) |
| `CSI r;c H` | `moveRenderCaret` | move the caret to row r, column c (1-based) |
| `CSI n J` | `eraseScreen` | 0 = caret to end of screen, 1 = start of screen to caret, 2 = whole screen (3, saved lines, is ignored) |
| `CSI n K` | `eraseLine` | 0 = caret to end of line, 1 = start of line to caret, 2 = whole line |
| `CSI n P` | `deleteCharacters` | delete n characters |
| `CSI ?1049 h` / `l` | `setPrivateMode` / `unsetPrivateMode` | switch to and from the alternate screen, saving and restoring the caret |

Any other final letter is tokenized and parsed but then ignored.

## Adding a sequence

1. Add a `case` for the final letter (or for the private-mode number) in `setAnsi`, `setPrivateMode` or `unsetPrivateMode`.
2. Put the behavior in a new `RenderGrid` method, declared in `include/RenderGrid.h` and defined with the other CSI handlers at the end of `src/RenderGrid.cpp`.
3. Update both carets (see [screen-model.md](screen-model.md)).
