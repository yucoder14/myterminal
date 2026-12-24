# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on. The map is split into one file per header (and its source) under `map/`, mirroring `include/`.

**Do not read the files in `map/` up front.** Use this index to find the one file that covers the symbol you need, and open only that file, only when you need the symbol's lines in context. To find a symbol whose file you do not know, search for it: `grep -rn 'symbolName' map/`.

Line numbers are a snapshot: when code moves, update the matching file in `map/` (see `CLAUDE.md`).

## Top level

| Map file | Types (and other symbols) |
|---|---|
| [`MyTerminalApp`](map/MyTerminalApp.md) | `MyTerminalApp`, `MyTerminalApp::AppWindow` (12 functions, 1 constant) |
| [`Menu`](map/Menu.md) | — (9 constants) |

## `widgets/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/Events`](map/widgets/Events.md) | — (6 event types) |
| [`widgets/WindowDestroyer`](map/widgets/WindowDestroyer.md) | `WindowDestroyer` (3 functions) |

## `widgets/pages/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/pages/Pages`](map/widgets/pages/Pages.md) | `Pages<Page>` (19 functions) |
| [`widgets/pages/Books`](map/widgets/pages/Books.md) | `Books<Page>` (10 functions, 1 constant) |
| [`widgets/pages/SinglePage`](map/widgets/pages/SinglePage.md) | `SinglePage<Page>` (5 functions) |

## `widgets/panes/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/panes/Pane`](map/widgets/panes/Pane.md) | `Pane` (7 functions) |
| [`widgets/panes/SinglePane`](map/widgets/panes/SinglePane.md) | `SinglePane` (2 functions) |
| [`widgets/panes/MultiPane`](map/widgets/panes/MultiPane.md) | `MultiPane` (28 functions) |

## `widgets/panes/core/`

The wx-free half of the panes: the split layout.

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/panes/core/Panes`](map/widgets/panes/core/Panes.md) | `Orientation`, `Direction`, `Rect`, `Sash` (14 constants) |
| [`widgets/panes/core/SplitTree`](map/widgets/panes/core/SplitTree.md) | `SplitTree`, `SplitTree::Node`, `SplitTree::Step`, `SplitTree::Segment` (27 functions) |

## `widgets/terminal/`

The wx half of the terminal widget.

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/terminal/wxTerminal`](map/widgets/terminal/wxTerminal.md) | `wxTerminal` (23 functions) |

## `widgets/terminal/core/shell/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/terminal/core/shell/Shell`](map/widgets/terminal/core/shell/Shell.md) | `Shell` (11 functions, 1 constant) |

## `widgets/terminal/core/layers/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/terminal/core/layers/Grid`](map/widgets/terminal/core/layers/Grid.md) | `Grid` (27 functions) |
| [`widgets/terminal/core/layers/Handlers`](map/widgets/terminal/core/layers/Handlers.md) | `TokenHandler`, `CsiHandler` (2 constants) |
| [`widgets/terminal/core/layers/LineBuffer`](map/widgets/terminal/core/layers/LineBuffer.md) | `LineBuffer`, `LineBuffer::Row`, `LineBuffer::Line` (47 functions) |
| [`widgets/terminal/core/layers/Pen`](map/widgets/terminal/core/layers/Pen.md) | `PenSlot`, `Pen` (5 functions) |
| [`widgets/terminal/core/layers/RenderGrid`](map/widgets/terminal/core/layers/RenderGrid.md) | `RenderGrid` (27 functions) |
| [`widgets/terminal/core/layers/Screen`](map/widgets/terminal/core/layers/Screen.md) | `Screen` (48 functions) |
| [`widgets/terminal/core/layers/Terminal`](map/widgets/terminal/core/layers/Terminal.md) | `Terminal` (18 functions) |
| [`widgets/terminal/core/layers/Viewport`](map/widgets/terminal/core/layers/Viewport.md) | `Viewport` (10 functions) |

## `widgets/terminal/core/parsers/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/terminal/core/parsers/ParsedAnsi`](map/widgets/terminal/core/parsers/ParsedAnsi.md) | `ParsedAnsi` (10 functions) |
| [`widgets/terminal/core/parsers/PtyParser`](map/widgets/terminal/core/parsers/PtyParser.md) | `PtyParser` (4 functions) |
| [`widgets/terminal/core/parsers/Utf8Codec`](map/widgets/terminal/core/parsers/Utf8Codec.md) | `Utf8Codec` (5 functions) |

## `widgets/terminal/core/values/`

| Map file | Types (and other symbols) |
|---|---|
| [`widgets/terminal/core/values/Cell`](map/widgets/terminal/core/values/Cell.md) | `Style`, `CellWidth`, `Cell`, `SgrCode` (2 functions) |
| [`widgets/terminal/core/values/Color`](map/widgets/terminal/core/values/Color.md) | `ColorKind`, `Color`, `Rgb`, `ColorFormat` (2 functions, 13 constants) |
| [`widgets/terminal/core/values/Commands`](map/widgets/terminal/core/values/Commands.md) | `EraseMode`, `EscapeCommand`, `PrivateMode` |
| [`widgets/terminal/core/values/Keys`](map/widgets/terminal/core/values/Keys.md) | `Arrow` (9 constants) |
| [`widgets/terminal/core/values/Mouse`](map/widgets/terminal/core/values/Mouse.md) | `MouseButton`, `MouseTracking`, `MousePointer` (10 constants) |
| [`widgets/terminal/core/values/Reports`](map/widgets/terminal/core/values/Reports.md) | `DeviceReport` (11 constants) |
| [`widgets/terminal/core/values/Setting`](map/widgets/terminal/core/values/Setting.md) | `Setting`, `Setting::Fonts` (1 constant) |
| [`widgets/terminal/core/values/Tokens`](map/widgets/terminal/core/values/Tokens.md) | `ControlChar`, `PtyDataType`, `PtyData`, `StringIntroducer` (6 constants) |
| [`widgets/terminal/core/values/Unicode`](map/widgets/terminal/core/values/Unicode.md) | — (24 constants) |
