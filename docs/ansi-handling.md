# Escape-sequence handling

[← Architecture](../ARCHITECTURE.md)

Bytes from the pty go through two stages:

1. **Tokenizing** (`GetPtyData`, `src/ptyData.cpp`) splits the byte stream into typed `PtyData` tokens.
2. **Parsing** (`ParseAnsiString`, `src/ansi.cpp`) breaks the contents of one CSI token into a command and its arguments.

## Tokenizer state machine

```mermaid
stateDiagram-v2
    [*] --> Normal
    Normal --> Normal: control byte → BELL/BACKSPACE/TAB/NEWLINE/CARRAIGE token
    Normal --> Normal: other byte → PRINTABLE token
    Normal --> Esc: 0x1B
    Esc --> Csi: '['
    Esc --> Normal: other byte → ESCAPE token
    Csi --> Csi: parameter byte (appended to tmp)
    Csi --> Normal: letter or '@' → ANSI token (ansicode = tmp)
```

- The state is two flags, `ESC` and `CSI`, plus a `vector<char> tmp`. The caller passes them in by pointer.
- Control bytes (BEL 7, BS 8, TAB 9, LF 10, CR 13) map directly to a `PtyDataType`. They are matched before the `ESC` and `CSI` states are checked.
- `Terminal::ReadFromPty` pushes a token onto the queue only when neither flag is set, so only complete tokens are queued.
- The byte constants (`BELL_CHAR`, `ESCAPE_CHAR`, and so on) and the `PtyDataType` enum are in `include/ptyData.h`.

## CSI parser

`RenderGrid::SetAnsi` (`src/ansiRenderGrid.cpp`) turns the token's bytes into a string and passes it to `ParseAnsiString`. That function uses regular expressions to fill in a `PANSI`:

| Field | Rule |
|---|---|
| `privateMode` | set when the string starts with `?` |
| `setMode` | set when the string starts with `=` |
| `mode` | the final letter |
| `args` | every run of digits, as integers |

## Supported sequences

`SetAnsi` dispatches on `mode` with a `switch`:

| Sequence | Handler | Effect |
|---|---|---|
| `CSI n C` | inline | move the caret right n columns (default 1) |
| `CSI r;c H` | `MoveRenderCaret` | move the caret to row r, column c (1-based) |
| `CSI n J` | `EraseScreen` | 0 = caret to end of screen, 1 = start of screen to caret, 2 = whole screen (3, saved lines, is ignored) |
| `CSI n K` | `EraseLine` | 0 = caret to end of line, 1 = start of line to caret, 2 = whole line |
| `CSI n P` | `DeleteCharacters` | delete n characters |
| `CSI ?1049 h` / `l` | `SetPrivateMode` / `UnsetPrivateMode` | switch to and from the alternate screen, saving and restoring the caret |

Any other final letter is tokenized and parsed but then ignored.

## Adding a sequence

1. Add a `case` for the final letter (or for the private-mode number) in `SetAnsi`, `SetPrivateMode` or `UnsetPrivateMode`.
2. Put the behavior in a new `RenderGrid` method, declared in `include/backend.h` and defined in `src/ansiRenderGrid.cpp`.
3. Update both carets (see [screen-model.md](screen-model.md)).
