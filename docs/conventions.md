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
- **Exceptions:** methods that override a wxWidgets virtual keep the wx name (`MyTerminalApp::OnInit`, and `wxTerminal::OnReadWaiting`, `OnWriteWaiting` and `OnExceptionWaiting` from `wxEventLoopSourceHandler`). Calls into the wx API and wx macros keep their own names.
- **Event handlers** are named `on<Event>` (`onResize`, `onShellExit`). `render` and `processKeyPress` say what they do instead.
- **Parameters** should not shadow members. Give them a distinct name (`bytes` for the buffer passed to `Shell::read`, not `read_buffer`).

## Files

- **Group by topic.** Plain value types, enums and constants that belong together share one header in `widgets/terminal/core/values/`, named after the topic: everything about the mouse is in `Mouse.h` (`MouseButton`, `MouseTracking`, the `MOUSE_*` constants), everything about colour in `Color.h`, and so on. There is no catch-all constants file; a new constant goes in the header for its topic, or a new topic header.
- **A class with behaviour keeps its own header and `.cpp`**, named after it in PascalCase (`RenderGrid.h`, `RenderGrid.cpp`). Its header may also hold small types that only it uses (`PenSlot` in `Pen.h`).
- Each class has a single `.cpp` file. Do not split a class across several sources.
- **A class template keeps its header and `.cpp` too** (`Pages`, `Books`, `SinglePage`), but the `.cpp` is compiled through the header, not on its own:
  - The header declares the class, then ends with `#define MYTERMINAL_<NAME>_TEMPLATE` and `#include "<path>/<Name>.cpp"`, the source's path from `src/` (CMake puts both `include/` and `src/` on the include path).
  - The `.cpp` wraps its template definitions in `#ifdef MYTERMINAL_<NAME>_TEMPLATE … #endif`, so the build's glob compiles it to an empty object.
  - Non-template definitions that belong to the same header go in an `#else` branch of that guard, which is compiled only in the `.cpp`'s own translation unit.
  - Includes needed only by the definitions go in the `.cpp`, as for any other class.
- A struct may group related fields into nested structs (`Setting::Fonts`, read as `settings.fonts`).
- Constant tables are defined as `inline const` in the header for their topic. A layer's dispatch tables share one header (`TOKEN_HANDLERS` and `CSI_HANDLERS` in `widgets/terminal/core/layers/Handlers.h`). Never hide a table in an anonymous namespace.

## Directories

Code is grouped by widget. `MyTerminalApp` (the `wxApp` entry point) sits at the top of `include/` and `src/`. Each widget has its own directory under `widgets/`, and new widgets go there too. A `.cpp` goes in the same sub-directory as its header.

| Directory | Holds | May include |
|---|---|---|
| top level | `MyTerminalApp` (the app: frames, containers, menu bar, ownership of panes) and `Menu.h` (menu ids) | `widgets/`, and wx |
| `widgets/` | `Events.h`: the custom event types the widgets and the app share; `WindowDestroyer`: the `std::unique_ptr` deleter for wx windows | wx |
| `widgets/pages/` | the page containers: `Pages`, their abstract base; `Books`, with tabs (`wxAuiNotebook`); `SinglePage`, with one page | `widgets/Events.h`, and wx |
| `widgets/panes/` | the pages: `Pane`, the abstract base that owns terminals; `SinglePane`, with one terminal; `MultiPane`, with terminals split into a tree | `widgets/Events.h`, `widgets/WindowDestroyer.h`, `widgets/panes/core/`, `widgets/terminal/`, and wx |
| `widgets/panes/core/` | the panes' wx-free layout: `Panes.h` (layout types, sizes, pane keys, frame colours) and `SplitTree` | the standard library and `widgets/terminal/core/values/` |
| `widgets/terminal/` | the terminal widget's wx half: `wxTerminal` | `widgets/terminal/core/`, and wx |
| `widgets/terminal/core/values/` | enums, constants and plain structs grouped by topic (`Cell.h`, `Color.h`, `Commands.h`, `Keys.h`, `Mouse.h`, `Reports.h`, `Setting.h`, `Tokens.h`, `Unicode.h`); header only | the standard library and other `values/` headers |
| `widgets/terminal/core/parsers/` | turning bytes into tokens and commands (`PtyParser`, `ParsedAnsi`, `Utf8Codec`) | `values/` |
| `widgets/terminal/core/layers/` | the wx-free screen model, the view over it and the facade over both (`Screen`, `LineBuffer`, `Grid`, `RenderGrid`, `Viewport`, `Terminal`) | `values/`, `parsers/` |
| `widgets/terminal/core/shell/` | the shell process on a pty (`Shell`); POSIX only | `values/` |

- **A widget separates its wx code from its wx-free code.** In `widgets/terminal/`, only the files at the top level (`wxTerminal`) use wx; everything under `core/` uses only the standard library and POSIX. A new widget with a wx-free half follows the same shape (`widgets/<name>/` for the wx class, `widgets/<name>/core/` for the rest).
- wxWidgets headers are included only in the top-level files, `widgets/Events.h`, `widgets/WindowDestroyer.h`, `widgets/pages/`, `widgets/panes/` and the top level of `widgets/terminal/`, never under a `core/` directory.
- A constant table that points to a layer's functions lives with that layer, not in `values/` (`TOKEN_HANDLERS` and `CSI_HANDLERS` are in `widgets/terminal/core/layers/Handlers.h`), so `values/` never depends on another directory.
- Include project headers by their full path from `include/`: `#include "widgets/terminal/core/layers/Screen.h"`, not `#include "Screen.h"` or `#include "layers/Screen.h"`.

## Enums

- Use `enum class`, not plain `enum`, so the values stay scoped and do not leak into the global namespace.
- Values are `UPPER_SNAKE` and are always written qualified: `PtyDataType::ANSI`.
- **No magic numbers in a `switch`.** When the cases of a `switch` are a closed set of numeric codes, give them names in an `enum class` and switch on that (`case EraseMode::TO_START:`, not `case 1:`), and pass the enum, not an `int`, to the function that switches. When the numbers come from a protocol, set each enum value to its wire value, so that converting at the boundary is a single `static_cast` (`static_cast<EraseMode>(csi.arg(0, 0))`). Unknown values then fall into `default:`.
- **An enum is only for several cases.** When the code acts on a single value, give that value a named constant in the topic header under `widgets/terminal/core/values/` and test it with an `if`, instead of an `enum class` with one member and a `switch` with one case.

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
  - wxWidgets owns its lifetime (windows and sizers given to a parent; the pointer is a non-owning view after `.release()`);
  - the app or a widget owns a wx window: hold it in a `std::unique_ptr<T, WindowDestroyer>` (`widgets/WindowDestroyer.h`), whose deleter calls `Destroy()` (never `delete`), as `MyTerminalApp` does for its frames and panes and `Pane` for its terminals;
- **No explicit `new`.** Create objects with `std::make_unique` and pass ownership on by moving the `std::unique_ptr` (a container's `addPage` returns one, and the app moves it into its window's `panes`). `WindowDestroyer` converts from `std::default_delete`, so `std::make_unique<wxFrame>(…)` moves straight into a `std::unique_ptr<wxFrame, WindowDestroyer>`. When wx takes ownership itself (sizers, menus, a menu bar, a container given to its frame's sizer), call `.release()` only in the call that hands the object to wx: `frame->SetSizer(sizer.release())`. Events that are queued are posted by value with `wxPostEvent`, not allocated for `QueueEvent`.
  - a C API requires one (`forkpty(&master_fd, …)`, `execvp(…, argv.data())`).

## Formatting

- Indent with tabs.
- **No fixed-size buffers.** Do not use C arrays (`char buf[N]`, `const char X[] = "…"`, `const char *argv[] = {…}`) or C string and memory functions (`strncpy`, `memcpy`, `memset`). Use `std::vector` for byte buffers that grow at run time, `std::string` for text that is built up, and `constexpr std::string_view` for constant strings. When a POSIX call needs raw memory, pass `vec.data()` and `vec.size()`.
- Write pointers and references next to the name: `const PtyData &data`, `wxEventLoopSource *pty_source`.

## Comments

The source files have no comments. Design notes belong in `docs/`, and the research log is `notes.md`.
