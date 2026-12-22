# Conventions

[← Architecture](../ARCHITECTURE.md)

- **Indentation:** tabs.
- **Naming:** types and methods use `PascalCase`; members and locals use `camelCase`; constants use `UPPER_SNAKE` (`ESCAPE_CHAR`). There is one exception, `Grid::isNull`.
- **Spelling:** `CARRAIGE` and `SetCarraige` are misspelled consistently across files. Rename them in every file at once or not at all. `GetRenderGridiWidth` has a typo in its name.
- **Method definitions:** written fully qualified (`GRID::RenderGrid::SetAnsi`) even in files that have `using namespace GRID;`.
- **Headers:**
  - Headers that are included in many places put `using namespace std;` at file scope, so every file that includes them gets it.
  - Only `terminal.h` has an include guard (`#pragma once`). The other headers rely on each translation unit including them only once.
- **Comments:** the source files currently contain no comments. Design notes belong in `docs/`, and the research log is `notes.md`.
