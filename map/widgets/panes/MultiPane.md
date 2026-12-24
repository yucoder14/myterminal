# `include/widgets/panes/MultiPane.h` / `src/widgets/panes/MultiPane.cpp`

[Back to the index](../../../MAP.md)

A [`Pane`](Pane.md) that splits its area into terminals laid out by a [`SplitTree`](core/SplitTree.md): Option+: / Option+" splits, Option+arrow focus, Ctrl+Option+arrow and divider drag resize, Shift+arrow / Shift+click selection, Option+s sync. See [docs/feats/panes.md](../../../docs/feats/panes.md).

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MultiPane` | class | `include/widgets/panes/MultiPane.h:16` | — |
| `MultiPane::MultiPane` | constructor | `include/widgets/panes/MultiPane.h:18` | inline |
| `MultiPane::activeTerminal` | override | `include/widgets/panes/MultiPane.h:33` | `src/widgets/panes/MultiPane.cpp:11` |
| `MultiPane::terminalRemoved` | override (protected) | `include/widgets/panes/MultiPane.h:37` | `src/widgets/panes/MultiPane.cpp:15` |
| `MultiPane::addTerminal` | method | `include/widgets/panes/MultiPane.h:40` | `src/widgets/panes/MultiPane.cpp:37` |
| `MultiPane::terminal` | method | `include/widgets/panes/MultiPane.h:41` | `src/widgets/panes/MultiPane.cpp:45` |
| `MultiPane::area` | method | `include/widgets/panes/MultiPane.h:42` | `src/widgets/panes/MultiPane.cpp:51` |
| `MultiPane::relayout` | method | `include/widgets/panes/MultiPane.h:43` | `src/widgets/panes/MultiPane.cpp:57` |
| `MultiPane::split` | override | `include/widgets/panes/MultiPane.h:34` | `src/widgets/panes/MultiPane.cpp:67` |
| `MultiPane::focusPane` | method | `include/widgets/panes/MultiPane.h:44` | `src/widgets/panes/MultiPane.cpp:74` |
| `MultiPane::focusNeighbor` | method | `include/widgets/panes/MultiPane.h:45` | `src/widgets/panes/MultiPane.cpp:84` |
| `MultiPane::resizeActive` | method | `include/widgets/panes/MultiPane.h:46` | `src/widgets/panes/MultiPane.cpp:91` |
| `MultiPane::extendSelection` | method | `include/widgets/panes/MultiPane.h:47` | `src/widgets/panes/MultiPane.cpp:103` |
| `MultiPane::toggleSelected` | method | `include/widgets/panes/MultiPane.h:48` | `src/widgets/panes/MultiPane.cpp:115` |
| `MultiPane::toggleSync` | method | `include/widgets/panes/MultiPane.h:49` | `src/widgets/panes/MultiPane.cpp:127` |
| `MultiPane::deliver` | method | `include/widgets/panes/MultiPane.h:50` | `src/widgets/panes/MultiPane.cpp:141` |
| `MultiPane::sashAt` | method | `include/widgets/panes/MultiPane.h:51` | `src/widgets/panes/MultiPane.cpp:154` |
| `MultiPane::arrowDirection` | static method | `include/widgets/panes/MultiPane.h:52` | `src/widgets/panes/MultiPane.cpp:164` |
| `MultiPane::isSplitKey` | static method | `include/widgets/panes/MultiPane.h:53` | `src/widgets/panes/MultiPane.cpp:182` |
| `MultiPane::onSize` | method | `include/widgets/panes/MultiPane.h:55` | `src/widgets/panes/MultiPane.cpp:193` |
| `MultiPane::onPaint` | method | `include/widgets/panes/MultiPane.h:56` | `src/widgets/panes/MultiPane.cpp:198` |
| `MultiPane::onChildFocus` | method | `include/widgets/panes/MultiPane.h:57` | `src/widgets/panes/MultiPane.cpp:233` |
| `MultiPane::onCharHook` | method | `include/widgets/panes/MultiPane.h:58` | `src/widgets/panes/MultiPane.cpp:242` |
| `MultiPane::onTerminalKey` | method | `include/widgets/panes/MultiPane.h:59` | `src/widgets/panes/MultiPane.cpp:274` |
| `MultiPane::onShiftClick` | method | `include/widgets/panes/MultiPane.h:60` | `src/widgets/panes/MultiPane.cpp:283` |
| `MultiPane::onMouseDown` | method | `include/widgets/panes/MultiPane.h:61` | `src/widgets/panes/MultiPane.cpp:292` |
| `MultiPane::onMouseUp` | method | `include/widgets/panes/MultiPane.h:62` | `src/widgets/panes/MultiPane.cpp:302` |
| `MultiPane::onMouseMotion` | method | `include/widgets/panes/MultiPane.h:63` | `src/widgets/panes/MultiPane.cpp:313` |
| `MultiPane::onCaptureLost` | method | `include/widgets/panes/MultiPane.h:64` | `src/widgets/panes/MultiPane.cpp:331` |
| `MultiPane::tree` | member | `include/widgets/panes/MultiPane.h:19` | — |
| `MultiPane::active_id` | member | `include/widgets/panes/MultiPane.h:19` | — |
| `MultiPane::selected` | member | `include/widgets/panes/MultiPane.h:68` | — |
| `MultiPane::synced` | member | `include/widgets/panes/MultiPane.h:69` | — |
| `MultiPane::dragging` | member | `include/widgets/panes/MultiPane.h:70` | — |
