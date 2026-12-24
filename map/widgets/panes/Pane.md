# `include/widgets/panes/Pane.h` / `src/widgets/panes/Pane.cpp`

[Back to the index](../../../MAP.md)

Abstract page: a `wxWindow` that owns its terminals. Lays nothing out itself: `SinglePane` uses a sizer, `MultiPane` places its terminals by hand.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Pane` | abstract class | `include/widgets/panes/Pane.h:14` | — |
| `Pane::Pane` | constructor | `include/widgets/panes/Pane.h:16` | inline |
| `Pane::SetFocus` | override | `include/widgets/panes/Pane.h:21` | `src/widgets/panes/Pane.cpp:5` |
| `Pane::activeTerminal` | pure virtual | `include/widgets/panes/Pane.h:22` | — |
| `Pane::closeActive` | method | `include/widgets/panes/Pane.h:23` | `src/widgets/panes/Pane.cpp:14` |
| `Pane::split` | virtual method (no-op) | `include/widgets/panes/Pane.h:24` | `src/widgets/panes/Pane.cpp:24` |
| `Pane::terminalRemoved` | virtual method (protected, no-op) | `include/widgets/panes/Pane.h:27` | `src/widgets/panes/Pane.cpp:27` |
| `Pane::terminals` | member (protected) | `include/widgets/panes/Pane.h:29` | — |
| `Pane::onTerminalCloseRequest` | method | `include/widgets/panes/Pane.h:32` | `src/widgets/panes/Pane.cpp:30` |
