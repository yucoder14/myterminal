# Project layout and build

[← Architecture](../ARCHITECTURE.md)

## Directory structure

```
CMakeLists.txt        build definition (the only build system)
ARCHITECTURE.md       high-level architecture
README.md             goals checklist, prerequisites, build steps
notes.md              learning notes and research log
docs/                 detailed design documentation
include/              all headers
  main.h              MyApp: the wxApp entry point
  frame.h             MyFrame: the top-level window
  terminal.h          Terminal: the widget (pty, input, event-driven reads, painting)
  backend.h           Cell, Grid, RenderGrid: the screen model
  ptyData.h           PtyData and PtyDataType: tokens produced from the pty bytes
  ansi.h              ParsedAnsi and parseAnsiString: the CSI sequence parser
  constants.h         escape sequences sent for the arrow keys
src/                  one or more .cpp files per header
  main.cpp            MyApp::OnInit
  frame.cpp           MyFrame constructor
  terminal.cpp        Terminal: shell spawn, fd event source, read, key input, render, resize, shell exit
  ptyData.cpp         getPtyData: byte-level tokenizer
  ansi.cpp            parseAnsiString
  grid.cpp            Grid
  renderGrid.cpp      RenderGrid: caret, dispatch, newline and scrolling
  ansiRenderGrid.cpp  RenderGrid: CSI command handlers (erase, cursor, alternate screen)
misc/                 ignored by git: experiments and scratch files
build/                ignored by git: CMake build tree
```

## Organizing rules

- Declarations go in `include/` and definitions in `src/`.
- Sources include headers by bare name (`#include "backend.h"`). CMake puts `include/` on the include path, so no relative paths are needed.
- `RenderGrid` is split across two `.cpp` files on purpose:
  - `renderGrid.cpp` holds the basic writing and caret logic.
  - `ansiRenderGrid.cpp` holds the handlers that are only reached through ANSI escape sequences, which is the code that grows the fastest.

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
