# `include/widgets/panes/Pane.h` / `src/widgets/panes/Pane.cpp`

[Back to the index](../../../MAP.md)

Abstract page: a `wxWindow` with a vertical sizer that owns its terminals.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Pane` | abstract class | `include/widgets/panes/Pane.h:13` | — |
| `Pane::Pane` | constructor | `include/widgets/panes/Pane.h:15` | inline |
| `Pane::SetFocus` | override | `include/widgets/panes/Pane.h:21` | `src/widgets/panes/Pane.cpp:5` |
| `Pane::activeTerminal` | pure virtual | `include/widgets/panes/Pane.h:22` | — |
| `Pane::terminals` | member (protected) | `include/widgets/panes/Pane.h:25` | — |
| `Pane::onTerminalCloseRequest` | method | `include/widgets/panes/Pane.h:28` | `src/widgets/panes/Pane.cpp:14` |
