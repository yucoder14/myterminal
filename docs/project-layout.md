# Project layout and build

[← Architecture](../ARCHITECTURE.md)

## Directory structure

```
CMakeLists.txt        build definition (the only build system)
ARCHITECTURE.md       high-level architecture
README.md             goals checklist, prerequisites, build steps
notes.md              learning notes and research log
docs/                 detailed design documentation
include/              all headers, one type per file, named after the type
  MyApp.h             MyApp: the wxApp entry point
  MyFrame.h           MyFrame: the top-level window
  wxTerminal.h        wxTerminal: the widget (fd event source, input, painting, resize)
  Shell.h             Shell: the shell process on a pty (spawn, read, write, window size, close)
  Cell.h              Cell: one character cell (header only)
  Setting.h           Setting: appearance settings, settings.background and settings.fonts (header only)
  Screen.h            Screen: screen interface (virtual primitives, shared token and CSI handlers)
  EraseMode.h         enum class EraseMode: what an erase covers, valued as the CSI J/K parameter (header only)
  LineBuffer.h        LineBuffer: main screen, logical lines, reflow, scrollback
  Grid.h              Grid: alternate screen, fixed rows × cols
  RenderGrid.h        RenderGrid: owns both screens, dispatches tokens and CSI commands
  PrivateMode.h       enum class PrivateMode: DEC private modes RenderGrid acts on, valued as their CSI ? number (header only)
  PtyData.h           PtyData, enum class PtyDataType, enum class ControlChar (header only)
  PtyParser.h         PtyParser: byte tokenizer that turns pty bytes into PtyData tokens
  ParsedAnsi.h        ParsedAnsi: one CSI sequence, parsed in its constructor
  Constants.h         escape sequences sent for the arrow keys (header only)
  TokenHandlers.h     TOKEN_HANDLERS: token type → Screen handler table (header only)
  CsiHandlers.h       CSI_HANDLERS: CSI final letter → Screen handler table (header only)
src/                  one .cpp per header that has out-of-line definitions
  MyApp.cpp           IMPLEMENT_APP, MyApp::OnInit
  MyFrame.cpp         MyFrame constructor
  wxTerminal.cpp      wxTerminal: fd event source, key input, render, resize, shell exit
  Shell.cpp           Shell: forkpty, non-blocking drain, TIOCSWINSZ, SIGHUP and waitpid
  LineBuffer.cpp      LineBuffer
  Grid.cpp            Grid
  Screen.cpp          Screen: token and CSI handlers built on the primitives
  RenderGrid.cpp      RenderGrid: token dispatch, CSI dispatch, screen switching
  PtyParser.cpp       PtyParser: tokenizer state machine
  ParsedAnsi.cpp      ParsedAnsi: constructor (regex parsing), argument accessors
misc/                 ignored by git: experiments and scratch files
build/                ignored by git: CMake build tree
```

## Organizing rules

- Declarations go in `include/` and definitions in `src/`.
- **One type per file.** A header declares at most one struct or class, and the file is named after it in PascalCase (`RenderGrid.h`, `RenderGrid.cpp`). An enum may sit next to the struct it describes (`PtyDataType` in `PtyData.h`).
- A class has exactly one `.cpp` file.
- Plain data structs (`Cell`, `PtyData`, `Setting`), the `EraseMode` and `PrivateMode` enums, and constant-only headers (`Constants.h`, `TokenHandlers.h`, `CsiHandlers.h`) have no `.cpp`. Each constant table gets its own header, named after it.
- Sources include headers by bare name (`#include "RenderGrid.h"`). CMake puts `include/` on the include path, so no relative paths are needed.

## Build

```
cmake -B build
cmake --build build
./build/myterminal
```

- `CMakeLists.txt` collects `src/*.cpp` with `file(GLOB … CONFIGURE_DEPENDS)`, so a new `.cpp` file is picked up without editing the build.
- wxWidgets is found with `find_package(wxWidgets COMPONENTS core base)`, which on macOS goes through `wx-config`. It is installed with `brew install wxwidgets`.
- `forkpty` comes from `<util.h>` in macOS libSystem, so no extra library is linked. A Linux port would need `<pty.h>` and `-lutil`.
- `compile_commands.json` is exported to `build/` for clangd and other editor tooling.
- The default build type is Debug.
- Always build out of source, into `build/`. Running `cmake .` in the repository root leaves `CMakeCache.txt`, `CMakeFiles/`, a generated `Makefile` and other files in the root.
