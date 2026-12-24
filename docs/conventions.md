# Conventions

[← Architecture](../ARCHITECTURE.md)

## Naming

| Kind | Style | Examples |
|---|---|---|
| Classes, structs, enums | `PascalCase` | `RenderGrid`, `ParsedAnsi`, `PtyDataType` |
| Functions and methods | `camelCase` | `fitGridToWindow`, `lineFeed`, `onResize` |
| Local variables and parameters | `snake_case` | `bytes_read`, `master_fd`, `parsed_ansi` |
| Member variables | `snake_case` | `cursor_offset`, `pending_wrap`, `master_fd` |
| Constants and enum values | `UPPER_SNAKE` | `ARROW_UP`, `ControlChar::ESCAPE`, `PtyDataType::CARRIAGE` |
| Header guards | `MYTERMINAL_<FILE>_H` | `MYTERMINAL_RENDERGRID_H` |
| Files | `PascalCase`, named after the class they declare or the topic they group | `RenderGrid.h`, `RenderGrid.cpp`, `Mouse.h` |

- **`wxTerminal`** is the one type not in PascalCase. Its `wx` prefix marks it as the wxWidgets widget, apart from the wx-free core (`Shell`, `PtyParser`, `RenderGrid`). Its files are named after it (`wxTerminal.h`, `wxTerminal.cpp`).
- **Exceptions:** methods that override a wxWidgets virtual keep the wx name (`MyApp::OnInit`, and `wxTerminal::OnReadWaiting`, `OnWriteWaiting` and `OnExceptionWaiting` from `wxEventLoopSourceHandler`). Calls into the wx API and wx macros keep their own names.
- **Event handlers** are named `on<Event>` (`onResize`, `onShellExit`). `render` and `processKeyPress` say what they do instead.
- **Parameters** should not shadow members. Give them a distinct name (`bytes` for the buffer passed to `Shell::read`, not `read_buffer`).

## Files

- **Group by topic.** Plain value types, enums and constants that belong together share one header in `values/`, named after the topic: everything about the mouse is in `Mouse.h` (`MouseButton`, `MouseTracking`, the `MOUSE_*` constants), everything about colour in `Color.h`, and so on. There is no catch-all constants file; a new constant goes in the header for its topic, or a new topic header.
- **A class with behaviour keeps its own header and `.cpp`**, named after it in PascalCase (`RenderGrid.h`, `RenderGrid.cpp`). Its header may also hold small types that only it uses (`PenSlot` in `Pen.h`).
- Each class has a single `.cpp` file. Do not split a class across several sources.
- A struct may group related fields into nested structs (`Setting::Fonts`, read as `settings.fonts`).
- Constant tables are defined as `inline const` in the header for their topic. A layer's dispatch tables share one header (`TOKEN_HANDLERS` and `CSI_HANDLERS` in `layers/Handlers.h`). Never hide a table in an anonymous namespace.

## Directories

Headers in `include/` and sources in `src/` are grouped by role, and a `.cpp` goes in the same sub-directory as its header:

| Directory | Holds | May include |
|---|---|---|
| `values/` | enums, constants and plain structs grouped by topic (`Cell.h`, `Color.h`, `Commands.h`, `Keys.h`, `Mouse.h`, `Reports.h`, `Setting.h`, `Tokens.h`); header only | the standard library and other `values/` headers |
| `parsers/` | turning bytes into tokens and commands (`PtyParser`, `ParsedAnsi`, `Utf8Codec`) | `values/` |
| `layers/` | the wx-free screen model, the view over it and the facade over both (`Screen`, `LineBuffer`, `Grid`, `RenderGrid`, `Viewport`, `Terminal`) | `values/`, `parsers/` |
| `core/` | the shell process on a pty (`Shell`); POSIX only | `values/` |
| `gui/` | everything that uses wxWidgets (`MyApp`, `MyFrame`, `wxTerminal`) | any of the above, and wx |

- wxWidgets headers are included only in `gui/`.
- A constant table that points to a layer's functions lives with that layer, not in `values/` (`TOKEN_HANDLERS` and `CSI_HANDLERS` are in `layers/Handlers.h`), so `values/` never depends on another directory.
- Include project headers by their path from `include/`: `#include "layers/Screen.h"`, not `#include "Screen.h"`.

## Enums

- Use `enum class`, not plain `enum`, so the values stay scoped and do not leak into the global namespace.
- Values are `UPPER_SNAKE` and are always written qualified: `PtyDataType::ANSI`.
- **No magic numbers in a `switch`.** When the cases of a `switch` are a closed set of numeric codes, give them names in an `enum class` and switch on that (`case EraseMode::TO_START:`, not `case 1:`), and pass the enum, not an `int`, to the function that switches. When the numbers come from a protocol, set each enum value to its wire value, so that converting at the boundary is a single `static_cast` (`static_cast<EraseMode>(csi.arg(0, 0))`). Unknown values then fall into `default:`.
- **An enum is only for several cases.** When the code acts on a single value, give that value a named constant in the topic header under `values/` and test it with an `if`, instead of an `enum class` with one member and a `switch` with one case.

## Headers

- Every header has an `#ifndef MYTERMINAL_<FILE>_H` / `#define` / `#endif` guard. Do not use `#pragma once`.
- **No `using namespace` in any header.** Write every standard-library name in full: `std::vector`, `std::deque`.
- Do not use `typedef struct X X;`. It is not needed in C++.
- **Include what you use.** A header includes only what its declarations need. Includes needed only by the implementation (POSIX headers, `<regex>`, `<iostream>`, a topic header used only for its constants) go in the `.cpp` file.
- Include order: the file's own header, then standard-library headers, then system and POSIX headers, then wx headers, then other project headers.

## Source files

- Source files also write `std::` in full instead of using `using namespace`.
- **No anonymous (private) namespaces.** File-local helpers, types and tables go in their own header instead.
- Methods are defined outside the class body with the class name (`void RenderGrid::applyAnsi(...)`). Only constructors are defined inline in the header.

## Pointers and references

- **Prefer references.** Use `const T &` for inputs that are only read (`applyAnsi(const PtyData &ansi)`). Use `T &` for inputs that are changed and for output parameters (`cursor(int &row, int &col)`, `formatRawData(std::deque<PtyData> &queue)`). Return `T &` for things that always exist (`const Screen &getActiveScreen()`).
- **Use a pointer only when a reference cannot work:**
  - the value can be null (`wxEventLoopSource *pty_source`, or `const Cell *cellAt(...)`, which returns null for an empty cell);
  - it is reseated (`Screen *active`, which switches between the main and alternate screens);
  - wxWidgets owns its lifetime (windows and sizers created with `new` and given to a parent);
  - a C API requires one (`forkpty(&master_fd, …)`, `execvp(…, argv.data())`).

## Formatting

- Indent with tabs.
- **No fixed-size buffers.** Do not use C arrays (`char buf[N]`, `const char X[] = "…"`, `const char *argv[] = {…}`) or C string and memory functions (`strncpy`, `memcpy`, `memset`). Use `std::vector` for byte buffers that grow at run time, `std::string` for text that is built up, and `constexpr std::string_view` for constant strings. When a POSIX call needs raw memory, pass `vec.data()` and `vec.size()`.
- Write pointers and references next to the name: `const PtyData &data`, `wxEventLoopSource *pty_source`.

## Comments

The source files have no comments. Design notes belong in `docs/`, and the research log is `notes.md`.
