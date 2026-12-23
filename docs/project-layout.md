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
  Terminal.h          Terminal: the widget (pty, input, event-driven reads, painting)
  Cell.h              Cell: one character cell (header only)
  Grid.h              Grid: cell storage, scrollback and the absolute caret
  RenderGrid.h        RenderGrid: viewport, main/alternate screens, terminal semantics
  PtyData.h           PtyData, enum class PtyDataType, byte constants, getPtyData
  ParsedAnsi.h        ParsedAnsi and parseAnsiString: the CSI sequence parser
  Constants.h         escape sequences sent for the arrow keys (header only)
src/                  one .cpp per header that has out-of-line definitions
  MyApp.cpp           IMPLEMENT_APP, MyApp::OnInit
  MyFrame.cpp         MyFrame constructor
  Terminal.cpp        Terminal: shell spawn, fd event source, read, key input, render, resize, shell exit
  Grid.cpp            Grid
  RenderGrid.cpp      RenderGrid: caret, dispatch, newline and scrolling, then the CSI handlers
  PtyData.cpp         getPtyData: byte-level tokenizer
  ParsedAnsi.cpp      parseAnsiString
misc/                 ignored by git: experiments and scratch files
build/                ignored by git: CMake build tree
```

## Organizing rules

- Declarations go in `include/` and definitions in `src/`.
- **One type per file.** A header declares at most one struct or class, and the file is named after it in PascalCase (`RenderGrid.h`, `RenderGrid.cpp`). An enum may sit next to the struct it describes (`PtyDataType` in `PtyData.h`), and so may the free function that produces the struct (`getPtyData`, `parseAnsiString`).
- A class has exactly one `.cpp` file. `RenderGrid.cpp` lists the basic writing and caret methods first, then the handlers that are only reached through ANSI escape sequences.
- Plain data structs with no out-of-line code (`Cell`) and constant-only headers (`Constants.h`) have no `.cpp`.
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
