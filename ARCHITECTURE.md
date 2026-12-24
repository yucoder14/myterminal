# myterminal architecture

myterminal is a terminal emulator for macOS written in C++17 with wxWidgets. It starts `/bin/bash` behind a pseudo-terminal (pty), sends the user's keystrokes to it, turns the shell's output into a grid of character cells, and draws that grid in a window.

This file is the high-level map. The details are in [`docs/`](docs/).

## Layers

The program has seven layers. Each layer depends only on the layers below it.

| Layer | Types and functions | Directory | Depends on | Responsibility |
|---|---|---|---|---|
| **GUI shell** | `MyTerminalApp`, `Pages`, `Books`, `SinglePage`, `Pane`, `SinglePane`, `MultiPane` (with the wx-free `SplitTree`) | top level, `widgets/pages/`, `widgets/panes/` (`core/` for `SplitTree`) | wxWidgets | Start the app, own the frames, the menu bar and each frame's panes; a page container (`Books`: tabs, `SinglePage`: one page, both derived from `Pages`) shows the panes in each frame, and each pane owns and lays out its terminals (`SinglePane`: one terminal; `MultiPane`: terminals split into a tree, with pane navigation, resizing and synced input) |
| **Controller / view** | `wxTerminal` (a `wxWindow`) | `widgets/terminal/` | wx, shell, facade | Register the shell's fd with the wx event loop, turn wx events (keys, mouse, focus, resize) into `Terminal` calls and write the bytes they return to the shell, paint cells |
| **Facade** | `Terminal` | `core/layers/` | parsing, view, model | The wx-free entry point to the terminal core: feed it shell output, ask it what to draw, and turn user input into the bytes to send (arrow keys, wheel, mouse and focus reports) |
| **View** | `Viewport` | `core/layers/` | model, standard library | Keep the scroll position and give the cells and cursor to draw, reading the `RenderGrid` through a `const` reference |
| **Shell** | `Shell` | `core/shell/` | POSIX only | Spawn the shell on a pty, drain its output, write input, set the window size, hang up and reap it on close |
| **Parsing** | `PtyParser`, `ParsedAnsi`, `Utf8Codec` | `core/parsers/` | standard library, POSIX locale (`wcwidth_l`) | Turn raw bytes into typed tokens (decoding UTF-8), and CSI strings into commands |
| **Model** | `RenderGrid`, `Pen`, `Screen` (`LineBuffer`, `Grid`), `Cell`, `Setting` | `core/layers/`, with `Cell` and `Setting` in `core/values/` | parsing types, standard library | Apply escape codes to the two screens; hold the screen contents, the cursor, the scrollback and the alternate screen |

The code is grouped by widget. `MyTerminalApp` sits at the top of `include/` and `src/`; each widget has a directory under `widgets/` (`pages/`, `panes/`, `terminal/`). The terminal widget keeps its wx half (`wxTerminal`) at the top of `widgets/terminal/` and its wx-free half under `widgets/terminal/core/`; the panes keep their split layout (`SplitTree`, `Panes.h`) wx-free under `widgets/panes/core/`; the Directory column above is relative to `widgets/terminal/` for the terminal's layers. Each directory has its headers under `include/` and its sources under `src/`. `core/values/` holds the enums, constants and plain structs that any layer may use; it is header only and depends on nothing else. See [docs/project-layout.md](docs/project-layout.md).

The shell, parsing and model layers do not include any wxWidgets header. What the screen should contain is decided apart from how it is drawn and how events arrive. That keeps the terminal core testable on its own and leaves the GUI toolkit replaceable.

## How the pieces connect

```mermaid
flowchart LR
    KB[keyboard] --> PK[wxTerminal::processKeyPress]
    PK -->|"shell.write"| SHELL[Shell: pty master fd]
    SHELL <--> SH[bash]
    EL[wx event loop: kqueue watches the fd] -->|readable| RW[wxTerminal::OnReadWaiting]
    RW -->|"shell.read"| SHELL
    RW -->|"terminal.feed"| TE[Terminal facade]
    TE --> TOK[PtyParser tokenizer]
    TOK --> Q[(deque&lt;PtyData&gt;)]
    Q --> RG[RenderGrid]
    RG --> G[(Screen: LineBuffer main / Grid alt)]
    RG -->|ANSI tokens| PA[ParsedAnsi]
    G --> VP[Viewport]
    WH[mouse wheel] -->|"terminal.wheel"| TE
    TE -->|scroll| VP
    VP --> R[wxTerminal::render]
```

- **Output:** the wx event loop wakes the app only when the pty has data. Bytes are turned into tokens, the tokens are applied to the active grid, `Viewport::update` checks whether the view must return to the bottom, and the window is repainted through `Terminal` and `Viewport`. All of that is one call, `terminal.feed(bytes)`, which returns the replies to write back to the shell.
- **Input:** keystrokes are translated into bytes and written to the pty. Nothing is drawn until the shell echoes it back.
- **Concurrency:** a single thread runs everything on the wx event loop. Nothing is shared between threads, so no locks are needed. The app does not wake up while idle.

### App model

How the app holds its windows and terminals, and how closing travels back up:

```mermaid
flowchart TB
    APP[MyTerminalApp] -->|"owns, one AppWindow per frame"| FR[wxFrame]
    FR -->|"sizer, owned by wx"| PG["Pages&lt;Pane&gt;: Books (tabs) or SinglePage (--single)"]
    PG -->|"shows as pages"| PN["Pane: MultiPane (tabs) or SinglePane (--single)"]
    APP -->|"owns, AppWindow::panes"| PN
    PN -->|"owns, Pane::terminals"| WT[wxTerminal]
    WT -.->|"EVT_TERMINAL_CLOSE_REQUEST"| PN
    PN -.->|"EVT_PAGE_CLOSE_REQUEST, once empty"| PG
    PG -.->|"EVT_PAGE_REMOVED, EVT_PAGES_EMPTY"| APP
```

- **Ownership** (solid arrows): the app owns each frame and the panes shown in it, and each pane owns its terminals, all through `std::unique_ptr<…, WindowDestroyer>`. The container belongs to wx, as a child in the frame's sizer. A `SinglePane` holds exactly one terminal; a `MultiPane` holds one or more, laid out by a `SplitTree`.
- **Closing** (dotted arrows): a terminal whose shell exits asks its pane to close it. A pane left with no terminal asks its container. The container removes the pane and tells the app, which destroys it, and closes the frame when its last page is gone. See [docs/feats/tabs.md](docs/feats/tabs.md).

## Key architectural decisions

- The model is kept separate from the view (`Cell`, `Screen`, `LineBuffer`, `Grid`, `RenderGrid` and `Viewport` have no dependency on wx). `Setting` (default colours, font size and face) and each cell's `Style` are wx-free plain data too; only `wxTerminal` turns them into wx colours and fonts.
- `MyTerminalApp` owns the frames, and each frame's panes in that frame's `AppWindow`; each `Pane` owns its terminals (a `SinglePane` exactly one, a `MultiPane` one or more in a split tree). The page containers (`Books`, `SinglePage`) only manage pages and keep no list of them. Their shared code (adding a page, the close request, the removal events) is in their abstract base `Pages<Page>`; each one implements only inserting, detaching and finding the current page. A container never destroys a page: it removes it and sends `EVT_PAGE_REMOVED` up the window chain to the app, which destroys it. A terminal whose shell exits asks its pane to close it (`EVT_TERMINAL_CLOSE_REQUEST`); an empty pane then asks its container. Every close (shell exit, ⌘W on the active pane, a tab's ×, closing a frame) goes through that one path. `MyTerminalApp` is a plain class that holds each container as a `Pages<Pane>`; it creates a `Books` or, with `--single`, a `SinglePage` at run time. See [docs/feats/tabs.md](docs/feats/tabs.md).
- The pty and the shell process are owned by `Shell`, which uses POSIX only; `wxTerminal` keeps just the wx side.
- Pty reads are event-driven: `shell.fd()` is registered with the GUI event loop (`wxEventLoopBase::AddSourceForFD`). The app neither polls with a timer nor uses a reader thread.
- Bytes are recognized by a state-machine tokenizer, and each token type and CSI command is dispatched through a table of pointers to `Screen` member functions.
- The main screen stores logical lines of any length, and wrapping is worked out from the current width when the screen is laid out, so resizing reflows the text instead of corrupting it.
- The main screen and the alternate screen (a fixed grid) implement one `Screen` interface; `RenderGrid` switches between them by repointing `Screen *active`.
- `wxTerminal` talks to the core through one facade, `Terminal`, which owns the `PtyParser`, the `RenderGrid` and the `Viewport`. Its calls are intents (`feed`, `typeArrow`, `wheel`, `mouseButton`, `focus`, `resize`, `cellAt`), and the ones that come from the user return the bytes to send. So `wxTerminal` never reaches through one object into another (no `a.b().c()` chains), and everything that is not wx, including the key and mouse encodings, can be driven without a GUI.
- Scrolling is kept out of the model. `Viewport` is a sibling of `RenderGrid`, not its owner: it reads the grid through a `const RenderGrid &` and keeps the scroll position as a logical-line anchor `(line, segment)` into the main screen, using `LineBuffer`'s const row API. The screens only know about the screen the shell addresses.
- Every visible cell in the rows the paint asks for (the update region) is redrawn on each paint (immediate-mode rendering). `render` changes the font, text colour and brush only when they differ from the last cell's, because on macOS each change rebuilds the graphics context's state.

## Documentation index

| Document | Contents |
|---|---|
| [docs/project-layout.md](docs/project-layout.md) | Directory structure, what each file holds, build setup |
| [docs/data-flow.md](docs/data-flow.md) | Step-by-step traces of startup, output, input and resize |
| [docs/ansi-handling.md](docs/ansi-handling.md) | Byte tokenizer state machine and supported CSI sequences |
| [docs/screen-model.md](docs/screen-model.md) | `Screen` interface, `LineBuffer` (logical lines, reflow, pending wrap, screen vs. view), `Grid` (alternate screen) |
| [docs/metrics.md](docs/metrics.md) | Tracking code and binary size per commit with `tools/metrics.sh` |
| [docs/feats/scroll.md](docs/feats/scroll.md) | Mouse-wheel scrolling: the event flow from the wheel to `Viewport` |
| [docs/feats/colors.md](docs/feats/colors.md) | Colors and highlights: SGR, the pen, background color erase and drawing |
| [docs/feats/vim.md](docs/feats/vim.md) | Running vim: scroll regions and line editing, replies to requests, mouse and focus reporting, control strings |
| [docs/feats/unicode.md](docs/feats/unicode.md) | Unicode: UTF-8 decoding, wide characters, combining marks and UTF-8 input |
| [docs/feats/tabs.md](docs/feats/tabs.md) | Tabs and windows: `MyTerminalApp`, `Pages`, `Books`, `SinglePage`, `Pane` and `SinglePane`; opening, switching and closing pages and terminals |
| [docs/feats/panes.md](docs/feats/panes.md) | Split panes: `MultiPane` and `SplitTree`; splitting, navigating, resizing, selecting and syncing input |
| [docs/design-paradigms.md](docs/design-paradigms.md) | The paradigms used, where, and why |
| [docs/conventions.md](docs/conventions.md) | Naming, formatting and header conventions |
| [docs/known-issues.md](docs/known-issues.md) | Known gaps and sharp edges in the current code |
| [docs/verification.md](docs/verification.md) | The Lean model of `Grid`, what is proved about it, and the cross-check against the C++ |
