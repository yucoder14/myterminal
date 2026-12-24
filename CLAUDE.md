# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

myterminal is a C++17 terminal emulator for macOS, built on wxWidgets 3.3 and a POSIX pty.

## Read before starting work

At the start of every session, read these three files before you change any code:

1. `docs/conventions.md`: naming, file grouping (classes one per file, values by topic), header rules, references before pointers, no fixed-size buffers, no anonymous namespaces, no comments.
2. `ARCHITECTURE.md`: the seven layers (GUI shell, controller/view `wxTerminal`, `Terminal` facade, `Viewport`, `Shell`, parsing, model), how they connect, and the key design decisions. It links to the detailed documents in `docs/`.
3. `MAP.md`: the index of the code map. It names, for each header, the file in `map/` that lists every class, function, enum and constant in it, with the file and line where each is declared and defined. Read only the index at the start; open a `map/` file only when you need that symbol's location in context (or `grep -rn 'symbolName' map/`).

The data path, for tracing a bug across layers:

- Output: pty fd → wx event loop (`wxTerminal::OnReadWaiting`) → `Terminal::feed` → `PtyParser` tokens → `RenderGrid` → `Screen` (`LineBuffer` main / `Grid` alt) → `Viewport` → paint.
- Input: wx key/mouse event → `Terminal` → bytes → `Shell::write`.

Before you fix a bug or add a feature, check `docs/known-issues.md`: it may already describe the gap. `notes.md` is the research log.

## Layer rule

Only the app (`MyTerminalApp`, `Menu.h`) and the wx files of each widget may include wxWidgets headers: `widgets/Events.h`, `widgets/WindowDestroyer.h`, `widgets/pages/` (`Pages`, `Books`, `SinglePage`), `widgets/panes/` (`Pane`, `SinglePane`, `MultiPane`) and the top level of `widgets/terminal/` (`wxTerminal`). Everything under `widgets/terminal/core/` (`shell/`, `parsers/`, `layers/`, `values/`) and `widgets/panes/core/` (`Panes.h`, `SplitTree`) uses only the standard library and POSIX. Keep it that way. New files go in the sub-directory for their role (see the Directories section of `docs/conventions.md`), and project headers are included by their path from `include/` (`#include "widgets/terminal/core/layers/Screen.h"`). A class template's header includes its own `.cpp` by its path from `src/`, behind a `MYTERMINAL_<NAME>_TEMPLATE` guard (see the Files section of `docs/conventions.md`).

## Keep them current

- After any change that adds, removes, renames or moves a class, function, enum or constant, update the matching file in `map/` (a new header gets a new `map/<dir>/<Name>.md` and a row in the `MAP.md` index; a new, renamed or removed type also changes its row in the index). Line numbers shift whenever code above them changes, so re-check the line numbers of the files you edited.
- When a design or convention changes, update the matching file in `docs/` and, if the change affects the layers or key decisions, `ARCHITECTURE.md`.
- A feature that spans several layers gets its own `docs/feats/<feature>.md` tracing it end to end (see `docs/feats/scroll.md`). Update it when that feature's code changes.
- When you fix something listed in `docs/known-issues.md`, remove it from that file.

## Build and run

Needs wxWidgets (`brew install wxWidgets`).

```
cmake -B build
cmake --build build
./build/myterminal
```

- Always build out of source into `build/`. Never commit the generated CMake files or the `myterminal` binary in the repository root.
- `./build/myterminal --single` runs the app with `SinglePage` (one pane per window) instead of `Books` (tabs). The choice is made at run time; there is one build. See `docs/feats/tabs.md`.
- The default build type is Debug. Sources are picked up by a recursive glob over `src/`, so new `.cpp` files need no CMake edit.
- `build/compile_commands.json` is exported for clangd. Ignore or delete any CMake files in the repo root (`CMakeCache.txt`, `Makefile`, `CMakeFiles/`, `compile_commands.json`, …): they are leftovers from an old in-source configure, and the root `compile_commands.json` is stale.
- There is no unit test suite and no linter. To verify a change, build it and run the app.
- `verification/` holds a Lean model of `Grid` with proofs (see `docs/verification.md`). After changing `src/widgets/terminal/core/layers/Grid.cpp`, update the model in `verification/Verification/Grid.lean`, then run `cd verification && lake build` (checks the proofs) and `python3 verification/cross/check.py` (compares the model with the C++).
- `tools/metrics.sh` records the code size and Release binary size of every new commit in `docs/metrics.csv` (see `docs/metrics.md`). Run it after committing, and commit the updated CSV with the next change.
- `misc/` is git-ignored scratch code (early experiments). `verification/` is a tracked Lean 4 project with its own Lake build. Neither is part of the CMake build; don't treat them as app sources.

## Working agreements

- Commit and push only when asked. Use conventional commit messages (`refactor:`, `fix:`, `docs:`, …).
- Plan first and wait for approval before a change that adds, removes or moves a class, crosses layers, or touches `src/widgets/terminal/core/layers/Grid.cpp` (which also needs the Lean model updated). Docs-only edits and fixes inside one file go ahead.
