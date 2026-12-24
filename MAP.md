# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on. The map is split into one file per header (and its source) under `map/`, mirroring `include/`.

**Do not read the files in `map/` up front.** Use this index to find the one file that covers the symbol you need, and open only that file, only when you need the symbol's lines in context. To find a symbol whose file you do not know, search for it: `grep -rn 'symbolName' map/`.

Line numbers are a snapshot: when code moves, update the matching file in `map/` (see `CLAUDE.md`).

## `core/`

| Map file | Types (and other symbols) |
|---|---|
| [`core/Shell`](map/core/Shell.md) | `Shell` (11 functions, 1 constant) |

## `gui/`

| Map file | Types (and other symbols) |
|---|---|
| [`gui/MyApp`](map/gui/MyApp.md) | `MyApp` (3 functions) |
| [`gui/MyFrame`](map/gui/MyFrame.md) | `MyFrame` (1 function) |
| [`gui/wxTerminal`](map/gui/wxTerminal.md) | `wxTerminal` (20 functions) |

## `layers/`

| Map file | Types (and other symbols) |
|---|---|
| [`layers/Grid`](map/layers/Grid.md) | `Grid` (27 functions) |
| [`layers/Handlers`](map/layers/Handlers.md) | `TokenHandler`, `CsiHandler` (2 constants) |
| [`layers/LineBuffer`](map/layers/LineBuffer.md) | `LineBuffer`, `LineBuffer::Row`, `LineBuffer::Line` (47 functions) |
| [`layers/Pen`](map/layers/Pen.md) | `PenSlot`, `Pen` (5 functions) |
| [`layers/RenderGrid`](map/layers/RenderGrid.md) | `RenderGrid` (27 functions) |
| [`layers/Screen`](map/layers/Screen.md) | `Screen` (48 functions) |
| [`layers/Terminal`](map/layers/Terminal.md) | `Terminal` (18 functions) |
| [`layers/Viewport`](map/layers/Viewport.md) | `Viewport` (10 functions) |

## `parsers/`

| Map file | Types (and other symbols) |
|---|---|
| [`parsers/ParsedAnsi`](map/parsers/ParsedAnsi.md) | `ParsedAnsi` (10 functions) |
| [`parsers/PtyParser`](map/parsers/PtyParser.md) | `PtyParser` (4 functions) |
| [`parsers/Utf8Codec`](map/parsers/Utf8Codec.md) | `Utf8Codec` (5 functions) |

## `values/`

| Map file | Types (and other symbols) |
|---|---|
| [`values/Cell`](map/values/Cell.md) | `Style`, `CellWidth`, `Cell`, `SgrCode` (2 functions) |
| [`values/Color`](map/values/Color.md) | `ColorKind`, `Color`, `Rgb`, `ColorFormat` (2 functions, 13 constants) |
| [`values/Commands`](map/values/Commands.md) | `EraseMode`, `EscapeCommand`, `PrivateMode` |
| [`values/Keys`](map/values/Keys.md) | `Arrow` (9 constants) |
| [`values/Mouse`](map/values/Mouse.md) | `MouseButton`, `MouseTracking`, `MousePointer` (10 constants) |
| [`values/Reports`](map/values/Reports.md) | `DeviceReport` (11 constants) |
| [`values/Setting`](map/values/Setting.md) | `Setting`, `Setting::Fonts` (1 constant) |
| [`values/Tokens`](map/values/Tokens.md) | `ControlChar`, `PtyDataType`, `PtyData`, `StringIntroducer` (6 constants) |
| [`values/Unicode`](map/values/Unicode.md) | — (24 constants) |
