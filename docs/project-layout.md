# Project layout and build

[← Architecture](../ARCHITECTURE.md)

## Directory structure

```
CMakeLists.txt        build definition (the only build system)
ARCHITECTURE.md       high-level architecture
README.md             goals checklist, prerequisites, build steps
notes.md              learning notes and research log
docs/                 detailed design documentation
  feats/              one write-up per feature, tracing it end to end (scroll.md, colors.md, vim.md)
include/              all headers, one type per file, named after the type, grouped by role
  values/             enums, constants and plain structs; header only, depends on no other directory
    Cell.h            Cell: one character cell (keycode and Style)
    Color.h           Color, enum class ColorKind: default, palette index or RGB
    ColorFormat.h     enum class ColorFormat: the 5 (palette) or 2 (RGB) after SGR 38/48
    Constants.h       escape sequences sent for the arrow keys (normal and application mode), replies to requests, mouse and focus reports, TERM_TYPE, byte ranges for the parser, SGR colour ranges, 256-colour cube and greys
    DeviceReport.h    enum class DeviceReport: CSI n requests answered, valued as their number
    EraseMode.h       enum class EraseMode: what an erase covers, valued as the CSI J/K parameter
    EscapeCommand.h   enum class EscapeCommand: ESC sequences Screen acts on, valued as the byte after ESC
    MouseButton.h     enum class MouseButton: button codes of a mouse report, valued as the code
    MouseTracking.h   enum class MouseTracking: which mouse events are reported (off, press, drag, motion)
    Palette.h         ANSI_PALETTE: the 16 basic and bright colours
    PrivateMode.h     enum class PrivateMode: DEC private modes RenderGrid acts on, valued as their CSI ? number
    PtyData.h         PtyData, enum class PtyDataType, enum class ControlChar
    Rgb.h             Rgb: one 24-bit colour
    Setting.h         Setting: appearance settings, settings.background, settings.foreground and settings.fonts
    SgrCode.h         enum class SgrCode: SGR attribute and colour codes, valued as their number
    StringIntroducer.h enum class StringIntroducer: bytes after ESC that open a control string (DCS, OSC, …)
    Style.h           Style: a cell's colours and attributes
  parsers/            turning pty bytes into tokens and commands
    PtyParser.h       PtyParser: byte tokenizer that turns pty bytes into PtyData tokens
    ParsedAnsi.h      ParsedAnsi: one CSI sequence, parsed in its constructor
  layers/             the wx-free screen model
    Screen.h          Screen: screen interface (virtual primitives, shared token and CSI handlers)
    LineBuffer.h      LineBuffer: main screen, logical lines, reflow, scrollback
    Grid.h            Grid: alternate screen, fixed rows × cols
    RenderGrid.h      RenderGrid: owns both screens, the SGR pen and the modes, dispatches tokens and CSI commands, queues replies
    TokenHandlers.h   TOKEN_HANDLERS: token type → Screen handler table (header only)
    CsiHandlers.h     CSI_HANDLERS: CSI final byte → Screen handler table (header only)
  core/               the shell process, POSIX only
    Shell.h           Shell: the shell process on a pty (spawn, read, write, window size, close)
  gui/                everything that uses wxWidgets
    MyApp.h           MyApp: the wxApp entry point
    MyFrame.h         MyFrame: the top-level window
    wxTerminal.h      wxTerminal: the widget (fd event source, input, painting, resize)
src/                  one .cpp per header that has out-of-line definitions, in the same sub-directory as its header
  parsers/
    PtyParser.cpp     PtyParser: tokenizer state machine
    ParsedAnsi.cpp    ParsedAnsi: constructor (regex parsing), argument accessors
  layers/
    Screen.cpp        Screen: token and CSI handlers built on the primitives
    LineBuffer.cpp    LineBuffer
    Grid.cpp          Grid
    RenderGrid.cpp    RenderGrid: token dispatch, CSI dispatch, screen switching
  core/
    Shell.cpp         Shell: forkpty (TERM set for the child), non-blocking drain, TIOCSWINSZ, SIGHUP and waitpid
  gui/
    MyApp.cpp         IMPLEMENT_APP, MyApp::OnInit
    MyFrame.cpp       MyFrame constructor
    wxTerminal.cpp    wxTerminal: fd event source, key input, render, resize, shell exit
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

- Declarations go in `include/` and definitions in `src/`, each in the sub-directory for its role (`values/`, `parsers/`, `layers/`, `core/`, `gui/`); a `.cpp` sits in the same sub-directory as its header. See [conventions.md](conventions.md#directories).
- **One type per file.** A header declares at most one struct or class, and the file is named after it in PascalCase (`RenderGrid.h`, `RenderGrid.cpp`). An enum may sit next to the struct it describes (`PtyDataType` in `PtyData.h`).
- A class has exactly one `.cpp` file.
- Plain data structs (`Cell`, `PtyData`, `Setting`), the value enums (`EraseMode`, `PrivateMode`, `MouseTracking`, …), and constant-only headers (`Constants.h`, `TokenHandlers.h`, `CsiHandlers.h`) have no `.cpp`. Each constant table gets its own header, named after it.
- Headers are included by their path from `include/` (`#include "layers/RenderGrid.h"`). CMake puts only `include/` on the include path.

## Build

```
cmake -B build
cmake --build build
./build/myterminal
```

- `CMakeLists.txt` collects every `.cpp` under `src/` with `file(GLOB_RECURSE … CONFIGURE_DEPENDS)`, so a new `.cpp` file, or a new sub-directory, is picked up without editing the build.
- wxWidgets is found with `find_package(wxWidgets COMPONENTS core base)`, which on macOS goes through `wx-config`. It is installed with `brew install wxwidgets`.
- `forkpty` comes from `<util.h>` in macOS libSystem, so no extra library is linked. A Linux port would need `<pty.h>` and `-lutil`.
- `compile_commands.json` is exported to `build/` for clangd and other editor tooling.
- The default build type is Debug.
- Always build out of source, into `build/`. Running `cmake .` in the repository root leaves `CMakeCache.txt`, `CMakeFiles/`, a generated `Makefile` and other files in the root.
