# Size metrics

[← Architecture](../ARCHITECTURE.md)

`docs/metrics.csv` records how large the code and the binary are at every commit on the current branch (first parent only, oldest first). `tools/metrics.sh` produces it.

## Running it

```
tools/metrics.sh              # add a row for every commit not yet in docs/metrics.csv
tools/metrics.sh --worktree   # print one row for the uncommitted working tree; changes nothing
```

The default mode is incremental, so after a commit it measures only the new commits. It measures each commit in a temporary git worktree, under `$METRICS_WORKDIR` (default `$TMPDIR/myterminal-metrics`), so your checkout and `build/` are never touched. Each commit is built in a fresh build directory, because an incremental build across commits can miss a newly added `.cpp`. A full backfill of the history takes about a minute and a half.

## Columns

| Column | Meaning |
|---|---|
| `commit`, `date`, `subject` | Short hash, commit date, first line of the message (commas removed) |
| `files` | Tracked `.h`, `.hpp`, `.cpp` and `.cc` files, without `misc/` and `verification/` |
| `lines` | All lines in those files |
| `code_lines` | Non-blank lines in those files (the code has no comments, so this is the code) |
| `text_bytes` | Size of the `__text` section (machine code) of a **Release** build of `myterminal` |
| `binary_bytes` | Size of that Release executable on disk |

- Sizes are from Release builds, because a Debug build is mostly debug information and unoptimized code. `__text` is the number to watch: the `__TEXT` segment is rounded to whole pages, and the file size includes the symbol table.
- wxWidgets is linked dynamically from Homebrew, so the sizes are the project's own code plus the wx templates and inline functions it instantiates.
- Commits before `872a24a` (the move to CMake) leave both sizes empty. They were built with a hand-written `src/Makefile` without optimization, so their sizes would not be comparable. A commit that fails to build also leaves them empty.
- The numbers depend on the compiler and the wxWidgets version installed when the row was measured. To compare across a toolchain upgrade, delete the CSV and backfill again.
