# Project layout and build

[← Architecture](../ARCHITECTURE.md)

## Directory structure

```
CMakeLists.txt        build definition (the only build system)
ARCHITECTURE.md       high-level architecture
README.md             goals checklist, prerequisites, build steps
notes.md              learning notes and research log
docs/                 detailed design documentation
  metrics.csv         code and binary size at every commit, written by tools/metrics.sh
  feats/              one write-up per feature, tracing it end to end (scroll.md, colors.md, vim.md, unicode.md, tabs.md, panes.md)
include/                           all headers; MyTerminalApp at the top, each widget in its own directory under widgets/
  MyTerminalApp.h                  MyTerminalApp: the wxApp; frames, containers (Pages<Pane>, Books or SinglePage with --single), menu bar, owns each frame's panes
  Menu.h                           menu ids (ID_NEW_TAB, ID_CLOSE_PANE, …) and TAB_SHORTCUTS
  widgets/                         one directory per widget
    Events.h                       EVT_PAGE_CLOSE_REQUEST, EVT_PAGE_REMOVED, EVT_PAGES_EMPTY, EVT_TERMINAL_CLOSE_REQUEST, EVT_TERMINAL_KEY, EVT_TERMINAL_SHIFT_CLICK: events shared by the widgets and the app
    WindowDestroyer.h              WindowDestroyer: std::unique_ptr deleter that calls Destroy() on a wx window
    pages/                         the page containers (class templates; definitions in their .cpp)
      Pages.h                      Pages<Page>: abstract base; adds pages, posts and handles close requests, sends the removal events
      Books.h                      Books<Page>: wxAuiNotebook + Pages, the tabbed container
      SinglePage.h                 SinglePage<Page>: wxPanel + Pages holding one page, for testing
    panes/                         the pages: panes that own terminals
      Pane.h                       Pane: abstract wxWindow that owns its terminals, forwards focus and closes a terminal on request
      SinglePane.h                 SinglePane: a Pane with exactly one wxTerminal (used with --single)
      MultiPane.h                  MultiPane: a Pane with terminals split into a tree; pane keys, divider drag, selection, synced input
      core/                        wx-free: the split layout
        Panes.h                    Orientation, Direction, Rect, Sash, sizes, pane keys, frame colours
        SplitTree.h                SplitTree: binary tree of splits; rects, dividers, neighbours, resizing
    terminal/                      the terminal widget: wx half at the top, wx-free half in core/
      wxTerminal.h                 wxTerminal: the widget (fd event source, wx events → Terminal calls, painting, resize)
      core/                        wx-free: the standard library and POSIX only
        values/                    enums, constants and plain structs; header only, depends on no other directory
          Cell.h                   Style (a cell's colours and attributes), Cell (keycode, Style, width, combining marks), enum classes CellWidth and SgrCode
          Color.h                  Color, ColorKind, Rgb, ColorFormat, ANSI_PALETTE, SGR colour ranges, 256-colour cube and greys
          Commands.h               enum classes EraseMode, EscapeCommand, PrivateMode: what Screen and RenderGrid act on, valued as on the wire
          Keys.h                   enum class Arrow, bytes sent for the arrow keys (normal and application mode), CONTROL_MASK
          Mouse.h                  enum classes MouseButton, MouseTracking, struct MousePointer, and the MOUSE_* report constants
          Reports.h                enum class DeviceReport, replies to requests, focus reports
          Setting.h                Setting (colours, fonts), TERM_TYPE
          Tokens.h                 PtyData, PtyDataType, ControlChar, StringIntroducer, the parser's byte ranges
          Unicode.h                UTF-8 masks and ranges, REPLACEMENT_CHARACTER, WIDE_COLUMNS, MAX_COMBINING_MARKS, UTF8_LOCALE
        parsers/                   turning pty bytes into tokens and commands
          PtyParser.h              PtyParser: byte tokenizer that turns pty bytes into PtyData tokens
          ParsedAnsi.h             ParsedAnsi: one CSI sequence, parsed in its constructor
          Utf8Codec.h              Utf8Codec: incremental UTF-8 decoder, encoder for typed input, character width
        layers/                    the wx-free screen model, the view and the facade
          Screen.h                 Screen: screen interface (virtual primitives, shared token and CSI handlers)
          LineBuffer.h             LineBuffer: main screen, logical lines, reflow, scrollback
          Grid.h                   Grid: alternate screen, fixed rows × cols
          Pen.h                    Pen: the current SGR style, SGR parsing, and the styles saved per screen (enum class PenSlot)
          RenderGrid.h             RenderGrid: owns both screens, the Pen and the modes, dispatches tokens and CSI commands, queues replies
          Viewport.h               Viewport: the scroll position over a const RenderGrid &, gives the cells and cursor to draw
          Terminal.h               Terminal: facade owning PtyParser, RenderGrid and Viewport; feed output, read cells, encode input
          Handlers.h               TOKEN_HANDLERS and CSI_HANDLERS: token type / CSI final byte → Screen handler tables (header only)
        shell/                     the shell process, POSIX only
          Shell.h                  Shell: the shell process on a pty (spawn, read, write, window size, close)
src/                               one .cpp per header that has out-of-line definitions, in the same sub-directory as its header
  Main.cpp                         wxIMPLEMENT_APP(MyTerminalApp)
  MyTerminalApp.cpp                MyTerminalApp: --single, windows, containers (makePages), panes, menus, removal events
  widgets/                         one directory per widget
    WindowDestroyer.cpp            WindowDestroyer::operator(): window->Destroy()
    pages/
      Pages.cpp                    Pages' template definitions (guarded, included by Pages.h)
      Books.cpp                    Books' template definitions (guarded, included by Books.h)
      SinglePage.cpp               SinglePage's template definitions (guarded, included by SinglePage.h)
    panes/
      Pane.cpp                     Pane: focus forwarding, closing a terminal (closeActive, terminalRemoved hook)
      SinglePane.cpp               SinglePane: its active terminal
      MultiPane.cpp                MultiPane: layout, focus, pane keys, Ctrl+a prefix, sync, divider drag, painting the frames
      core/
        SplitTree.cpp              SplitTree: split, remove, layout, sashes, neighbour, resize
    terminal/                      the terminal widget: wx half at the top, wx-free half in core/
      wxTerminal.cpp               wxTerminal: fd event source, key input, render, resize, shell exit
      core/                        wx-free: the standard library and POSIX only
        parsers/                   turning pty bytes into tokens and commands
          PtyParser.cpp            PtyParser: tokenizer state machine
          ParsedAnsi.cpp           ParsedAnsi: constructor (regex parsing), argument accessors
          Utf8Codec.cpp            Utf8Codec: decoding, encoding, character width
        layers/                    the wx-free screen model, the view and the facade
          Screen.cpp               Screen: token and CSI handlers built on the primitives
          LineBuffer.cpp           LineBuffer
          Grid.cpp                 Grid
          Pen.cpp                  Pen: SGR parsing, saving and restoring
          RenderGrid.cpp           RenderGrid: token dispatch, CSI dispatch, screen switching, replies
          Viewport.cpp             Viewport: scrolling, the rows of the view, returning to the bottom
          Terminal.cpp             Terminal: feeding output, arrow keys, wheel routing, mouse and focus reports
        shell/                     the shell process, POSIX only
          Shell.cpp                Shell: forkpty (TERM set for the child), non-blocking drain, TIOCSWINSZ, SIGKILL and waitpid
tools/                developer scripts
  metrics.sh          records code and Release binary size per commit in docs/metrics.csv (see metrics.md)
verification/         Lean 4 project: a model of Grid and proofs about it (see verification.md)
  Verification/Grid.lean        the model, one function per Grid method
  Verification/GridProofs.lean  the theorems
  Main.lean                     gridsim: runs the model on operations read from stdin
  cross/grid_driver.cpp         runs the real C++ Grid on the same operations
  cross/check.py                compares the two on random operation sequences
misc/                 ignored by git: experiments and scratch files
build/                ignored by git: CMake build tree
```

## Organizing rules

- Declarations go in `include/` and definitions in `src/`, each in the sub-directory for its widget and role (`MyTerminalApp` and `Menu.h` at the top; `widgets/Events.h`, `widgets/WindowDestroyer.h`, `widgets/pages/`, `widgets/panes/` with `widgets/panes/core/` for the wx-free split layout; `widgets/terminal/` for `wxTerminal` and `widgets/terminal/core/{values,parsers,layers,shell}/` for the wx-free code); a `.cpp` sits in the same sub-directory as its header. See [conventions.md](conventions.md#directories).
- **Classes one per file, values by topic.** A class with behaviour has its own header and `.cpp`, named after it (`RenderGrid.h`, `RenderGrid.cpp`). Plain structs, enums and constants are grouped by topic in `widgets/terminal/core/values/` (`Mouse.h`, `Color.h`, …). See [conventions.md](conventions.md#files).
- A class has exactly one `.cpp` file. For a class template (`Pages`, `Books`, `SinglePage`) the header includes its `.cpp`, whose definitions are guarded by `MYTERMINAL_<NAME>_TEMPLATE` so it compiles to nothing on its own. See [conventions.md](conventions.md#files).
- The topic headers in `widgets/terminal/core/values/` and `widgets/terminal/core/layers/Handlers.h` have no `.cpp`.
- Headers are included by their path from `include/` (`#include "widgets/terminal/core/layers/RenderGrid.h"`). CMake puts `include/` and `src/` on the include path; `src/` is there only so a template's header can include its `.cpp`.

## Build

```
cmake -B build
cmake --build build
./build/myterminal
```

- `CMakeLists.txt` collects every `.cpp` under `src/` with `file(GLOB_RECURSE … CONFIGURE_DEPENDS)`, so a new `.cpp` file, or a new sub-directory, is picked up without editing the build.
- wxWidgets is found with `find_package(wxWidgets COMPONENTS aui core base)` (`aui` for the `wxAuiNotebook` behind `Books`), which on macOS goes through `wx-config`. It is installed with `brew install wxwidgets`.
- `forkpty` comes from `<util.h>` in macOS libSystem, so no extra library is linked. A Linux port would need `<pty.h>` and `-lutil`.
- `compile_commands.json` is exported to `build/` for clangd and other editor tooling.
- The default build type is Debug.
- There is one build. The page container is chosen at run time: `Books` (tabs) by default, `SinglePage` (one pane per window) with `./build/myterminal --single`.
- Always build out of source, into `build/`. Running `cmake .` in the repository root leaves `CMakeCache.txt`, `CMakeFiles/`, a generated `Makefile` and other files in the root.
