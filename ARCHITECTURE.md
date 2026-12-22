# myterminal architecture

myterminal is a terminal emulator for macOS written in C++17 with wxWidgets. It starts `/bin/bash` behind a pseudo-terminal (pty), sends the user's keystrokes to it, turns the shell's output into a grid of character cells, and draws that grid in a window.

This file is the high-level map. The details are in [`docs/`](docs/).

## Layers

The program has four layers. Each layer depends only on the layers below it.

| Layer | Types and functions | Depends on | Responsibility |
|---|---|---|---|
| **GUI shell** | `MyApp`, `MyFrame` | wxWidgets | Start the app, create the window, lay out the widget |
| **Controller / view** | `Terminal` (a `wxWindow`) | wx, POSIX, `GRID` | Own the pty and the shell process, poll for output, send keystrokes, paint cells |
| **Parsing** | `GetPtyData`, `ParseAnsiString` | standard library only | Turn raw bytes into typed tokens, and CSI strings into commands |
| **Model** | `GRID::Grid`, `GRID::RenderGrid`, `GRID::Cell` | parsing types, standard library | Hold the screen contents, the caret, the scrollback and the alternate screen |

The parsing and model layers do not include any wxWidgets header. What the screen should contain is decided apart from how it is drawn and how events arrive. That keeps the terminal core testable on its own and leaves the GUI toolkit replaceable.

## How the pieces connect

```mermaid
flowchart LR
    KB[keyboard] --> PK[Terminal::ProcessKeyPress]
    PK -->|write| PTY[(pty master fd)]
    PTY <--> SH[bash]
    TM[wxTimer 1 ms → Terminal::Timer] -->|select, read| PTY
    TM --> TOK[GetPtyData tokenizer]
    TOK --> Q[(deque&lt;PtyData&gt;)]
    Q --> RG[GRID::RenderGrid]
    RG --> G[(GRID::Grid: main / alt)]
    RG -->|ANSI tokens| PA[ParseAnsiString]
    G --> R[Terminal::Render]
```

- **Output:** a timer polls the pty. Bytes are turned into tokens, the tokens are applied to the active grid, and the grid is repainted.
- **Input:** keystrokes are translated into bytes and written to the pty. Nothing is drawn until the shell echoes it back.
- **Concurrency:** a single thread runs everything on the wx event loop. Nothing is shared between threads, so no locks are needed.

## Key architectural decisions

- The model is kept separate from the view (`GRID` has no dependency on wx).
- The pty is polled from a single thread instead of being read by a reader thread.
- Bytes are recognized by a state-machine tokenizer, and each token type is dispatched with a `switch`.
- Scrollback and the visible screen are one growing buffer, with an offset (`rowTop`) to the first visible row.
- The alternate screen is a second `Grid`, chosen by swapping a pointer.
- Every visible cell is redrawn on each paint (immediate-mode rendering).

## Documentation index

| Document | Contents |
|---|---|
| [docs/project-layout.md](docs/project-layout.md) | Directory structure, what each file holds, build setup |
| [docs/data-flow.md](docs/data-flow.md) | Step-by-step traces of startup, output, input and resize |
| [docs/ansi-handling.md](docs/ansi-handling.md) | Byte tokenizer state machine and supported CSI sequences |
| [docs/screen-model.md](docs/screen-model.md) | `Cell`, `Grid` and `RenderGrid` internals, coordinate systems, scrollback |
| [docs/design-paradigms.md](docs/design-paradigms.md) | The paradigms used, where, and why |
| [docs/conventions.md](docs/conventions.md) | Naming, formatting and header conventions |
| [docs/known-issues.md](docs/known-issues.md) | Known gaps and sharp edges in the current code |
