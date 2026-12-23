# CLAUDE.md

myterminal is a C++17 terminal emulator for macOS, built on wxWidgets 3.3 and a POSIX pty.

## Read before starting work

At the start of every session, read these three files before you change any code:

1. `docs/conventions.md`: naming, one type per file, header rules, references before pointers, no fixed-size buffers, no anonymous namespaces, no comments.
2. `ARCHITECTURE.md`: the layers (GUI, controller and view, shell, parsing, model), how they connect, and the key design decisions. It links to the detailed documents in `docs/`.
3. `MAP.md`: every class, function, enum and constant, with the file and line where it is declared and defined. Use it to jump straight to the code.

## Keep them current

- After any change that adds, removes, renames or moves a class, function, enum or constant, update `MAP.md`. Line numbers shift whenever code above them changes, so re-check the line numbers of the files you edited.
- When a design or convention changes, update the matching file in `docs/` and, if the change affects the layers or key decisions, `ARCHITECTURE.md`.

## Build and run

```
cmake -B build
cmake --build build
./build/myterminal
```

Always build out of source into `build/`. Never commit the generated CMake files or the `myterminal` binary in the repository root.

## Working agreements

- Commit and push only when asked. Use conventional commit messages (`refactor:`, `fix:`, `docs:`, …).
- Larger changes are planned first, and implementation starts after the plan is approved.
