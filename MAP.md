# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on.
Line numbers are a snapshot: update this file whenever code moves (see `CLAUDE.md`).

| Header | Source |
|---|---|
| `include/values/Cell.h` | header only |
| `include/values/Color.h` | header only |
| `include/values/Commands.h` | header only |
| `include/layers/Grid.h` | `src/layers/Grid.cpp` |
| `include/layers/Handlers.h` | header only |
| `include/values/Keys.h` | header only |
| `include/layers/LineBuffer.h` | `src/layers/LineBuffer.cpp` |
| `include/values/Mouse.h` | header only |
| `include/gui/MyApp.h` | `src/gui/MyApp.cpp` |
| `include/gui/MyFrame.h` | `src/gui/MyFrame.cpp` |
| `include/parsers/ParsedAnsi.h` | `src/parsers/ParsedAnsi.cpp` |
| `include/layers/Pen.h` | `src/layers/Pen.cpp` |
| `include/parsers/PtyParser.h` | `src/parsers/PtyParser.cpp` |
| `include/layers/RenderGrid.h` | `src/layers/RenderGrid.cpp` |
| `include/values/Reports.h` | header only |
| `include/layers/Screen.h` | `src/layers/Screen.cpp` |
| `include/values/Setting.h` | header only |
| `include/core/Shell.h` | `src/core/Shell.cpp` |
| `include/layers/Terminal.h` | `src/layers/Terminal.cpp` |
| `include/values/Tokens.h` | header only |
| `include/values/Unicode.h` | header only |
| `include/parsers/Utf8Codec.h` | `src/parsers/Utf8Codec.cpp` |
| `include/layers/Viewport.h` | `src/layers/Viewport.cpp` |
| `include/gui/wxTerminal.h` | `src/gui/wxTerminal.cpp` |

## `include/values/Cell.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Style` | struct | `include/values/Cell.h:8` | — |
| `operator==(const Style &, const Style &)` | function | `include/values/Cell.h:20` | in header |
| `operator!=(const Style &, const Style &)` | function | `include/values/Cell.h:26` | in header |
| `CellWidth` | enum class | `include/values/Cell.h:30` | — |
| `Cell` | struct | `include/values/Cell.h:36` | — |
| `SgrCode` | enum class | `include/values/Cell.h:43` | — |

## `include/values/Color.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ColorKind` | enum class | `include/values/Color.h:6` | — |
| `Color` | struct | `include/values/Color.h:12` | — |
| `operator==(const Color &, const Color &)` | function | `include/values/Color.h:20` | in header |
| `operator!=(const Color &, const Color &)` | function | `include/values/Color.h:24` | in header |
| `Rgb` | struct | `include/values/Color.h:28` | — |
| `ColorFormat` | enum class | `include/values/Color.h:34` | — |
| `ANSI_PALETTE` | constant | `include/values/Color.h:39` | in header |
| `FOREGROUND_FIRST` | constant | `include/values/Color.h:58` | in header |
| `BACKGROUND_FIRST` | constant | `include/values/Color.h:59` | in header |
| `BRIGHT_FOREGROUND_FIRST` | constant | `include/values/Color.h:60` | in header |
| `BRIGHT_BACKGROUND_FIRST` | constant | `include/values/Color.h:61` | in header |
| `BASIC_COLOR_COUNT` | constant | `include/values/Color.h:62` | in header |
| `COLOR_CUBE_FIRST` | constant | `include/values/Color.h:64` | in header |
| `COLOR_CUBE_SIDE` | constant | `include/values/Color.h:65` | in header |
| `GRAYSCALE_FIRST` | constant | `include/values/Color.h:66` | in header |
| `GRAYSCALE_BASE` | constant | `include/values/Color.h:67` | in header |
| `GRAYSCALE_STEP` | constant | `include/values/Color.h:68` | in header |
| `COLOR_CUBE_BASE` | constant | `include/values/Color.h:69` | in header |
| `COLOR_CUBE_STEP` | constant | `include/values/Color.h:70` | in header |

## `include/values/Commands.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `EraseMode` | enum class | `include/values/Commands.h:4` | — |
| `EscapeCommand` | enum class | `include/values/Commands.h:11` | — |
| `PrivateMode` | enum class | `include/values/Commands.h:19` | — |

## `include/layers/Grid.h` / `src/layers/Grid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Grid` | class | `include/layers/Grid.h:10` | — |
| `Grid::Grid` | constructor | `include/layers/Grid.h:12` | `src/layers/Grid.cpp:7` |
| `Grid::putChar` | override | `include/layers/Grid.h:14` | `src/layers/Grid.cpp:60` |
| `Grid::combineChar` | override | `include/layers/Grid.h:15` | `src/layers/Grid.cpp:92` |
| `Grid::lineFeed` | override | `include/layers/Grid.h:16` | `src/layers/Grid.cpp:106` |
| `Grid::reverseIndex` | override | `include/layers/Grid.h:17` | `src/layers/Grid.cpp:115` |
| `Grid::carriageReturn` | override | `include/layers/Grid.h:18` | `src/layers/Grid.cpp:124` |
| `Grid::backspace` | override | `include/layers/Grid.h:19` | `src/layers/Grid.cpp:129` |
| `Grid::moveCursor` | override | `include/layers/Grid.h:20` | `src/layers/Grid.cpp:134` |
| `Grid::eraseInLine` | override | `include/layers/Grid.h:21` | `src/layers/Grid.cpp:140` |
| `Grid::eraseInDisplay` | override | `include/layers/Grid.h:22` | `src/layers/Grid.cpp:156` |
| `Grid::deleteChars` | override | `include/layers/Grid.h:23` | `src/layers/Grid.cpp:181` |
| `Grid::insertChars` | override | `include/layers/Grid.h:24` | `src/layers/Grid.cpp:193` |
| `Grid::eraseChars` | override | `include/layers/Grid.h:25` | `src/layers/Grid.cpp:207` |
| `Grid::setScrollRegion` | override | `include/layers/Grid.h:26` | `src/layers/Grid.cpp:212` |
| `Grid::insertRows` | override | `include/layers/Grid.h:27` | `src/layers/Grid.cpp:223` |
| `Grid::deleteRows` | override | `include/layers/Grid.h:28` | `src/layers/Grid.cpp:232` |
| `Grid::scrollRegionUp` | override | `include/layers/Grid.h:29` | `src/layers/Grid.cpp:241` |
| `Grid::scrollRegionDown` | override | `include/layers/Grid.h:30` | `src/layers/Grid.cpp:245` |
| `Grid::cellAt` | override | `include/layers/Grid.h:32` | `src/layers/Grid.cpp:249` |
| `Grid::cursor` | override | `include/layers/Grid.h:33` | `src/layers/Grid.cpp:258` |
| `Grid::resize` | override | `include/layers/Grid.h:34` | `src/layers/Grid.cpp:263` |
| `Grid::rowCount` | override | `include/layers/Grid.h:35` | `src/layers/Grid.cpp:282` |
| `Grid::regionCount` | method | `include/layers/Grid.h:38` | `src/layers/Grid.cpp:12` |
| `Grid::shiftUp` | method | `include/layers/Grid.h:39` | `src/layers/Grid.cpp:16` |
| `Grid::shiftDown` | method | `include/layers/Grid.h:40` | `src/layers/Grid.cpp:22` |
| `Grid::clearRow` | method | `include/layers/Grid.h:41` | `src/layers/Grid.cpp:28` |
| `Grid::breakWide` | method | `include/layers/Grid.h:42` | `src/layers/Grid.cpp:41` |

## `include/layers/Handlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `TokenHandler` | type alias | `include/layers/Handlers.h:10` | — |
| `TOKEN_HANDLERS` | constant | `include/layers/Handlers.h:12` | in header |
| `CsiHandler` | type alias | `include/layers/Handlers.h:21` | — |
| `CSI_HANDLERS` | constant | `include/layers/Handlers.h:23` | in header |

## `include/values/Keys.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Arrow` | enum class | `include/values/Keys.h:6` | — |
| `ARROW_UP` | constant | `include/values/Keys.h:13` | in header |
| `ARROW_DOWN` | constant | `include/values/Keys.h:14` | in header |
| `ARROW_RIGHT` | constant | `include/values/Keys.h:15` | in header |
| `ARROW_LEFT` | constant | `include/values/Keys.h:16` | in header |
| `APP_ARROW_UP` | constant | `include/values/Keys.h:18` | in header |
| `APP_ARROW_DOWN` | constant | `include/values/Keys.h:19` | in header |
| `APP_ARROW_RIGHT` | constant | `include/values/Keys.h:20` | in header |
| `APP_ARROW_LEFT` | constant | `include/values/Keys.h:21` | in header |
| `CONTROL_MASK` | constant | `include/values/Keys.h:23` | in header |

## `include/layers/LineBuffer.h` / `src/layers/LineBuffer.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `LineBuffer` | class | `include/layers/LineBuffer.h:12` | — |
| `LineBuffer::LineBuffer` | constructor | `include/layers/LineBuffer.h:14` | `src/layers/LineBuffer.cpp:7` |
| `LineBuffer::putChar` | override | `include/layers/LineBuffer.h:16` | `src/layers/LineBuffer.cpp:183` |
| `LineBuffer::combineChar` | override | `include/layers/LineBuffer.h:17` | `src/layers/LineBuffer.cpp:207` |
| `LineBuffer::lineFeed` | override | `include/layers/LineBuffer.h:18` | `src/layers/LineBuffer.cpp:223` |
| `LineBuffer::reverseIndex` | override | `include/layers/LineBuffer.h:19` | `src/layers/LineBuffer.cpp:240` |
| `LineBuffer::carriageReturn` | override | `include/layers/LineBuffer.h:20` | `src/layers/LineBuffer.cpp:251` |
| `LineBuffer::backspace` | override | `include/layers/LineBuffer.h:21` | `src/layers/LineBuffer.cpp:257` |
| `LineBuffer::moveCursor` | override | `include/layers/LineBuffer.h:22` | `src/layers/LineBuffer.cpp:266` |
| `LineBuffer::eraseInLine` | override | `include/layers/LineBuffer.h:23` | `src/layers/LineBuffer.cpp:288` |
| `LineBuffer::eraseInDisplay` | override | `include/layers/LineBuffer.h:24` | `src/layers/LineBuffer.cpp:324` |
| `LineBuffer::deleteChars` | override | `include/layers/LineBuffer.h:25` | `src/layers/LineBuffer.cpp:383` |
| `LineBuffer::insertChars` | override | `include/layers/LineBuffer.h:26` | `src/layers/LineBuffer.cpp:407` |
| `LineBuffer::eraseChars` | override | `include/layers/LineBuffer.h:27` | `src/layers/LineBuffer.cpp:434` |
| `LineBuffer::setScrollRegion` | override | `include/layers/LineBuffer.h:28` | `src/layers/LineBuffer.cpp:442` |
| `LineBuffer::insertRows` | override | `include/layers/LineBuffer.h:29` | `src/layers/LineBuffer.cpp:449` |
| `LineBuffer::deleteRows` | override | `include/layers/LineBuffer.h:30` | `src/layers/LineBuffer.cpp:452` |
| `LineBuffer::scrollRegionUp` | override | `include/layers/LineBuffer.h:31` | `src/layers/LineBuffer.cpp:455` |
| `LineBuffer::scrollRegionDown` | override | `include/layers/LineBuffer.h:32` | `src/layers/LineBuffer.cpp:458` |
| `LineBuffer::cellAt` | override | `include/layers/LineBuffer.h:34` | `src/layers/LineBuffer.cpp:461` |
| `LineBuffer::cursor` | override | `include/layers/LineBuffer.h:35` | `src/layers/LineBuffer.cpp:478` |
| `LineBuffer::resize` | override | `include/layers/LineBuffer.h:36` | `src/layers/LineBuffer.cpp:496` |
| `LineBuffer::rowCount` | override | `include/layers/LineBuffer.h:37` | `src/layers/LineBuffer.cpp:492` |
| `LineBuffer::Row` | type alias | `include/layers/LineBuffer.h:39` | — |
| `LineBuffer::screenTop` | method | `include/layers/LineBuffer.h:41` | `src/layers/LineBuffer.cpp:502` |
| `LineBuffer::rowAbove` | method | `include/layers/LineBuffer.h:42` | `src/layers/LineBuffer.cpp:506` |
| `LineBuffer::rowBelow` | method | `include/layers/LineBuffer.h:43` | `src/layers/LineBuffer.cpp:519` |
| `LineBuffer::rowExists` | method | `include/layers/LineBuffer.h:44` | `src/layers/LineBuffer.cpp:532` |
| `LineBuffer::cellAtRow` | method | `include/layers/LineBuffer.h:45` | `src/layers/LineBuffer.cpp:536` |
| `LineBuffer::cursorRow` | method | `include/layers/LineBuffer.h:46` | `src/layers/LineBuffer.cpp:553` |
| `LineBuffer::clampRow` | method | `include/layers/LineBuffer.h:47` | `src/layers/LineBuffer.cpp:557` |
| `LineBuffer::revision` | method | `include/layers/LineBuffer.h:48` | `src/layers/LineBuffer.cpp:563` |
| `LineBuffer::historyEpoch` | method | `include/layers/LineBuffer.h:49` | `src/layers/LineBuffer.cpp:567` |
| `LineBuffer::Line` | struct | `include/layers/LineBuffer.h:52` | — |
| `LineBuffer::pendingWrapActive` | method | `include/layers/LineBuffer.h:57` | `src/layers/LineBuffer.cpp:45` |
| `LineBuffer::cursorSegment` | method | `include/layers/LineBuffer.h:58` | `src/layers/LineBuffer.cpp:50` |
| `LineBuffer::cursorColumn` | method | `include/layers/LineBuffer.h:59` | `src/layers/LineBuffer.cpp:57` |
| `LineBuffer::segmentEnd` | method | `include/layers/LineBuffer.h:60` | `src/layers/LineBuffer.cpp:11` |
| `LineBuffer::segmentBegin` | method | `include/layers/LineBuffer.h:61` | `src/layers/LineBuffer.cpp:21` |
| `LineBuffer::segmentOf` | method | `include/layers/LineBuffer.h:62` | `src/layers/LineBuffer.cpp:32` |
| `LineBuffer::contentRows` | method | `include/layers/LineBuffer.h:63` | `src/layers/LineBuffer.cpp:65` |
| `LineBuffer::lineRows` | method | `include/layers/LineBuffer.h:64` | `src/layers/LineBuffer.cpp:79` |
| `LineBuffer::layout` | method | `include/layers/LineBuffer.h:65` | `src/layers/LineBuffer.cpp:87` |
| `LineBuffer::markDirty` | method | `include/layers/LineBuffer.h:66` | `src/layers/LineBuffer.cpp:105` |
| `LineBuffer::setCell` | method | `include/layers/LineBuffer.h:67` | `src/layers/LineBuffer.cpp:110` |
| `LineBuffer::recountWide` | method | `include/layers/LineBuffer.h:68` | `src/layers/LineBuffer.cpp:121` |
| `LineBuffer::breakWide` | method | `include/layers/LineBuffer.h:69` | `src/layers/LineBuffer.cpp:128` |
| `LineBuffer::truncateLine` | method | `include/layers/LineBuffer.h:70` | `src/layers/LineBuffer.cpp:148` |
| `LineBuffer::blankRange` | method | `include/layers/LineBuffer.h:71` | `src/layers/LineBuffer.cpp:154` |
| `LineBuffer::appendEmptyLines` | method | `include/layers/LineBuffer.h:72` | `src/layers/LineBuffer.cpp:171` |

## `include/values/Mouse.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MouseButton` | enum class | `include/values/Mouse.h:6` | — |
| `MouseTracking` | enum class | `include/values/Mouse.h:15` | — |
| `MousePointer` | struct | `include/values/Mouse.h:22` | — |
| `MOUSE_SGR_PREFIX` | constant | `include/values/Mouse.h:30` | in header |
| `MOUSE_LEGACY_PREFIX` | constant | `include/values/Mouse.h:31` | in header |
| `MOUSE_SGR_PRESS` | constant | `include/values/Mouse.h:32` | in header |
| `MOUSE_SGR_RELEASE` | constant | `include/values/Mouse.h:33` | in header |
| `MOUSE_SHIFT` | constant | `include/values/Mouse.h:34` | in header |
| `MOUSE_ALT` | constant | `include/values/Mouse.h:35` | in header |
| `MOUSE_CONTROL` | constant | `include/values/Mouse.h:36` | in header |
| `MOUSE_MOTION_FLAG` | constant | `include/values/Mouse.h:37` | in header |
| `MOUSE_LEGACY_OFFSET` | constant | `include/values/Mouse.h:38` | in header |
| `MOUSE_LEGACY_LAST` | constant | `include/values/Mouse.h:39` | in header |

## `include/gui/MyApp.h` / `src/gui/MyApp.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MyApp` | class | `include/gui/MyApp.h:6` | — |
| `MyApp::OnInit` | method | `include/gui/MyApp.h:8` | `src/gui/MyApp.cpp:6` |
| `DECLARE_APP(MyApp)` | wx macro | `include/gui/MyApp.h:11` | — |
| `IMPLEMENT_APP(MyApp)` | wx macro | — | `src/gui/MyApp.cpp:4` |

## `include/gui/MyFrame.h` / `src/gui/MyFrame.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MyFrame` | class | `include/gui/MyFrame.h:8` | — |
| `MyFrame::MyFrame` | constructor | `include/gui/MyFrame.h:10` | `src/gui/MyFrame.cpp:3` |

## `include/parsers/ParsedAnsi.h` / `src/parsers/ParsedAnsi.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ParsedAnsi` | class | `include/parsers/ParsedAnsi.h:8` | — |
| `ParsedAnsi::ParsedAnsi` | constructor | `include/parsers/ParsedAnsi.h:10` | `src/parsers/ParsedAnsi.cpp:8` |
| `ParsedAnsi::mode` | method | `include/parsers/ParsedAnsi.h:12` | `src/parsers/ParsedAnsi.cpp:32` |
| `ParsedAnsi::isPrivate` | method | `include/parsers/ParsedAnsi.h:13` | `src/parsers/ParsedAnsi.cpp:36` |
| `ParsedAnsi::hasPrefix` | method | `include/parsers/ParsedAnsi.h:14` | `src/parsers/ParsedAnsi.cpp:40` |
| `ParsedAnsi::prefix` | method | `include/parsers/ParsedAnsi.h:15` | `src/parsers/ParsedAnsi.cpp:44` |
| `ParsedAnsi::hasIntermediate` | method | `include/parsers/ParsedAnsi.h:16` | `src/parsers/ParsedAnsi.cpp:48` |
| `ParsedAnsi::args` | method | `include/parsers/ParsedAnsi.h:17` | `src/parsers/ParsedAnsi.cpp:52` |
| `ParsedAnsi::arg` | method | `include/parsers/ParsedAnsi.h:18` | `src/parsers/ParsedAnsi.cpp:56` |
| `ParsedAnsi::count` | method | `include/parsers/ParsedAnsi.h:19` | `src/parsers/ParsedAnsi.cpp:60` |
| `ParsedAnsi::position` | method | `include/parsers/ParsedAnsi.h:20` | `src/parsers/ParsedAnsi.cpp:64` |

## `include/layers/Pen.h` / `src/layers/Pen.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `PenSlot` | enum class | `include/layers/Pen.h:11` | — |
| `Pen` | class | `include/layers/Pen.h:16` | — |
| `Pen::style` | method | `include/layers/Pen.h:18` | `src/layers/Pen.cpp:6` |
| `Pen::selectGraphicRendition` | method | `include/layers/Pen.h:19` | `src/layers/Pen.cpp:18` |
| `Pen::save` | method | `include/layers/Pen.h:20` | `src/layers/Pen.cpp:10` |
| `Pen::restore` | method | `include/layers/Pen.h:21` | `src/layers/Pen.cpp:14` |
| `Pen::readExtendedColor` | method | `include/layers/Pen.h:24` | `src/layers/Pen.cpp:108` |

## `include/parsers/PtyParser.h` / `src/parsers/PtyParser.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `PtyParser` | class | `include/parsers/PtyParser.h:10` | — |
| `PtyParser::parse` | method | `include/parsers/PtyParser.h:12` | `src/parsers/PtyParser.cpp:115` |
| `PtyParser::startsString` | static method | `include/parsers/PtyParser.h:15` | `src/parsers/PtyParser.cpp:9` |
| `PtyParser::parseByte` | method | `include/parsers/PtyParser.h:16` | `src/parsers/PtyParser.cpp:29` |
| `PtyParser::emitPrintable` | method | `include/parsers/PtyParser.h:17` | `src/parsers/PtyParser.cpp:22` |

## `include/layers/RenderGrid.h` / `src/layers/RenderGrid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `RenderGrid` | class | `include/layers/RenderGrid.h:16` | — |
| `RenderGrid::RenderGrid(int rows, int cols)` | constructor | `include/layers/RenderGrid.h:18` | `src/layers/RenderGrid.cpp:11` |
| `RenderGrid::RenderGrid` | copy constructor | `include/layers/RenderGrid.h:19` | deleted |
| `RenderGrid::operator=` | copy assignment | `include/layers/RenderGrid.h:20` | deleted |
| `RenderGrid::getHeight` | method | `include/layers/RenderGrid.h:22` | `src/layers/RenderGrid.cpp:16` |
| `RenderGrid::getWidth` | method | `include/layers/RenderGrid.h:23` | `src/layers/RenderGrid.cpp:20` |
| `RenderGrid::altScreenActive` | method | `include/layers/RenderGrid.h:26` | `src/layers/RenderGrid.cpp:32` |
| `RenderGrid::appCursorKeys` | method | `include/layers/RenderGrid.h:27` | `src/layers/RenderGrid.cpp:36` |
| `RenderGrid::cursorVisible` | method | `include/layers/RenderGrid.h:28` | `src/layers/RenderGrid.cpp:40` |
| `RenderGrid::mouseTracking` | method | `include/layers/RenderGrid.h:29` | `src/layers/RenderGrid.cpp:44` |
| `RenderGrid::mouseSgr` | method | `include/layers/RenderGrid.h:30` | `src/layers/RenderGrid.cpp:48` |
| `RenderGrid::focusEvents` | method | `include/layers/RenderGrid.h:31` | `src/layers/RenderGrid.cpp:52` |
| `RenderGrid::takeReplies` | method | `include/layers/RenderGrid.h:32` | `src/layers/RenderGrid.cpp:56` |
| `RenderGrid::getActiveScreen` | method | `include/layers/RenderGrid.h:24` | `src/layers/RenderGrid.cpp:24` |
| `RenderGrid::mainScreen` | method | `include/layers/RenderGrid.h:25` | `src/layers/RenderGrid.cpp:28` |
| `RenderGrid::formatRawData` | method | `include/layers/RenderGrid.h:34` | `src/layers/RenderGrid.cpp:62` |
| `RenderGrid::resize` | method | `include/layers/RenderGrid.h:35` | `src/layers/RenderGrid.cpp:69` |
| `RenderGrid::applyToken` | method | `include/layers/RenderGrid.h:38` | `src/layers/RenderGrid.cpp:77` |
| `RenderGrid::applyAnsi` | method | `include/layers/RenderGrid.h:39` | `src/layers/RenderGrid.cpp:93` |
| `RenderGrid::answerRequest` | method | `include/layers/RenderGrid.h:40` | `src/layers/RenderGrid.cpp:123` |
| `RenderGrid::reportStatus` | method | `include/layers/RenderGrid.h:41` | `src/layers/RenderGrid.cpp:135` |
| `RenderGrid::reportAttributes` | method | `include/layers/RenderGrid.h:42` | `src/layers/RenderGrid.cpp:155` |
| `RenderGrid::setPrivateMode` | method | `include/layers/RenderGrid.h:43` | `src/layers/RenderGrid.cpp:166` |
| `RenderGrid::unsetPrivateMode` | method | `include/layers/RenderGrid.h:44` | `src/layers/RenderGrid.cpp:204` |
| `RenderGrid::enterAltScreen` | method | `include/layers/RenderGrid.h:45` | `src/layers/RenderGrid.cpp:239` |
| `RenderGrid::saveOrRestorePen` | method | `include/layers/RenderGrid.h:46` | `src/layers/RenderGrid.cpp:249` |
| `RenderGrid::applyPen` | method | `include/layers/RenderGrid.h:48` | `src/layers/RenderGrid.cpp:270` |
| `RenderGrid::activeSlot` | method | `include/layers/RenderGrid.h:47` | `src/layers/RenderGrid.cpp:266` |

## `include/values/Reports.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `DeviceReport` | enum class | `include/values/Reports.h:6` | — |
| `CSI` | constant | `include/values/Reports.h:11` | in header |
| `REPLY_SEPARATOR` | constant | `include/values/Reports.h:12` | in header |
| `CURSOR_REPORT_FINAL` | constant | `include/values/Reports.h:13` | in header |
| `DEVICE_STATUS_REQUEST` | constant | `include/values/Reports.h:14` | in header |
| `DEVICE_ATTRIBUTES_REQUEST` | constant | `include/values/Reports.h:15` | in header |
| `SECONDARY_ATTRIBUTES_PREFIX` | constant | `include/values/Reports.h:16` | in header |
| `STATUS_OK_REPLY` | constant | `include/values/Reports.h:17` | in header |
| `PRIMARY_ATTRIBUTES_REPLY` | constant | `include/values/Reports.h:18` | in header |
| `SECONDARY_ATTRIBUTES_REPLY` | constant | `include/values/Reports.h:19` | in header |
| `FOCUS_IN` | constant | `include/values/Reports.h:21` | in header |
| `FOCUS_OUT` | constant | `include/values/Reports.h:22` | in header |

## `include/layers/Screen.h` / `src/layers/Screen.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Screen` | class | `include/layers/Screen.h:11` | — |
| `Screen::~Screen` | destructor | `include/layers/Screen.h:13` | defaulted |
| `Screen::putChar` | pure virtual | `include/layers/Screen.h:15` | overridden in `LineBuffer`, `Grid` |
| `Screen::combineChar` | pure virtual | `include/layers/Screen.h:16` | overridden in `LineBuffer`, `Grid` |
| `Screen::lineFeed` | pure virtual | `include/layers/Screen.h:17` | overridden in `LineBuffer`, `Grid` |
| `Screen::reverseIndex` | pure virtual | `include/layers/Screen.h:18` | overridden in `LineBuffer`, `Grid` |
| `Screen::carriageReturn` | pure virtual | `include/layers/Screen.h:19` | overridden in `LineBuffer`, `Grid` |
| `Screen::backspace` | pure virtual | `include/layers/Screen.h:20` | overridden in `LineBuffer`, `Grid` |
| `Screen::moveCursor` | pure virtual | `include/layers/Screen.h:21` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInLine` | pure virtual | `include/layers/Screen.h:22` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInDisplay` | pure virtual | `include/layers/Screen.h:23` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteChars` | pure virtual | `include/layers/Screen.h:24` | overridden in `LineBuffer`, `Grid` |
| `Screen::insertChars` | pure virtual | `include/layers/Screen.h:25` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseChars` | pure virtual | `include/layers/Screen.h:26` | overridden in `LineBuffer`, `Grid` |
| `Screen::setScrollRegion` | pure virtual | `include/layers/Screen.h:27` | overridden in `LineBuffer`, `Grid` |
| `Screen::insertRows` | pure virtual | `include/layers/Screen.h:28` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteRows` | pure virtual | `include/layers/Screen.h:29` | overridden in `LineBuffer`, `Grid` |
| `Screen::scrollRegionUp` | pure virtual | `include/layers/Screen.h:30` | overridden in `LineBuffer`, `Grid` |
| `Screen::scrollRegionDown` | pure virtual | `include/layers/Screen.h:31` | overridden in `LineBuffer`, `Grid` |
| `Screen::cellAt` | pure virtual | `include/layers/Screen.h:33` | overridden in `LineBuffer`, `Grid` |
| `Screen::cursor` | pure virtual | `include/layers/Screen.h:34` | overridden in `LineBuffer`, `Grid` |
| `Screen::resize` | pure virtual | `include/layers/Screen.h:35` | overridden in `LineBuffer`, `Grid` |
| `Screen::rowCount` | pure virtual | `include/layers/Screen.h:36` | overridden in `LineBuffer`, `Grid` |
| `Screen::setPen` | method | `include/layers/Screen.h:38` | `src/layers/Screen.cpp:6` |
| `Screen::onPrintable` | method | `include/layers/Screen.h:40` | `src/layers/Screen.cpp:20` |
| `Screen::onBackspace` | method | `include/layers/Screen.h:41` | `src/layers/Screen.cpp:29` |
| `Screen::onTab` | method | `include/layers/Screen.h:42` | `src/layers/Screen.cpp:33` |
| `Screen::onCarriageReturn` | method | `include/layers/Screen.h:43` | `src/layers/Screen.cpp:39` |
| `Screen::onNewline` | method | `include/layers/Screen.h:44` | `src/layers/Screen.cpp:43` |
| `Screen::onEscape` | method | `include/layers/Screen.h:45` | `src/layers/Screen.cpp:47` |
| `Screen::cursorUp` | method | `include/layers/Screen.h:47` | `src/layers/Screen.cpp:73` |
| `Screen::cursorDown` | method | `include/layers/Screen.h:48` | `src/layers/Screen.cpp:79` |
| `Screen::cursorForward` | method | `include/layers/Screen.h:49` | `src/layers/Screen.cpp:85` |
| `Screen::cursorBackward` | method | `include/layers/Screen.h:50` | `src/layers/Screen.cpp:91` |
| `Screen::cursorToColumn` | method | `include/layers/Screen.h:51` | `src/layers/Screen.cpp:97` |
| `Screen::cursorToRow` | method | `include/layers/Screen.h:52` | `src/layers/Screen.cpp:103` |
| `Screen::cursorToPosition` | method | `include/layers/Screen.h:53` | `src/layers/Screen.cpp:109` |
| `Screen::eraseDisplay` | method | `include/layers/Screen.h:54` | `src/layers/Screen.cpp:113` |
| `Screen::eraseLine` | method | `include/layers/Screen.h:55` | `src/layers/Screen.cpp:117` |
| `Screen::deleteCharacters` | method | `include/layers/Screen.h:56` | `src/layers/Screen.cpp:121` |
| `Screen::insertCharacters` | method | `include/layers/Screen.h:57` | `src/layers/Screen.cpp:125` |
| `Screen::eraseCharacters` | method | `include/layers/Screen.h:58` | `src/layers/Screen.cpp:129` |
| `Screen::setMargins` | method | `include/layers/Screen.h:59` | `src/layers/Screen.cpp:133` |
| `Screen::insertLines` | method | `include/layers/Screen.h:60` | `src/layers/Screen.cpp:138` |
| `Screen::deleteLines` | method | `include/layers/Screen.h:61` | `src/layers/Screen.cpp:142` |
| `Screen::scrollContentUp` | method | `include/layers/Screen.h:62` | `src/layers/Screen.cpp:146` |
| `Screen::scrollContentDown` | method | `include/layers/Screen.h:63` | `src/layers/Screen.cpp:150` |
| `Screen::getPen` | method | `include/layers/Screen.h:66` | `src/layers/Screen.cpp:10` |
| `Screen::blankCell` | method | `include/layers/Screen.h:67` | `src/layers/Screen.cpp:14` |

## `include/values/Setting.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Setting` | struct | `include/values/Setting.h:9` | — |
| `Setting::Fonts` | nested struct | `include/values/Setting.h:10` | — |
| `TERM_TYPE` | constant | `include/values/Setting.h:20` | in header |

## `include/core/Shell.h` / `src/core/Shell.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Shell` | class | `include/core/Shell.h:9` | — |
| `Shell::Shell()` | constructor | `include/core/Shell.h:11` | defaulted |
| `Shell::~Shell` | destructor | `include/core/Shell.h:12` | `src/core/Shell.cpp:16` |
| `Shell::Shell` | copy constructor | `include/core/Shell.h:13` | deleted |
| `Shell::operator=` | copy assignment | `include/core/Shell.h:14` | deleted |
| `Shell::spawn` | method | `include/core/Shell.h:16` | `src/core/Shell.cpp:20` |
| `Shell::read` | method | `include/core/Shell.h:17` | `src/core/Shell.cpp:45` |
| `Shell::write` | method | `include/core/Shell.h:18` | `src/core/Shell.cpp:75` |
| `Shell::setWindowSize` | method | `include/core/Shell.h:19` | `src/core/Shell.cpp:81` |
| `Shell::close` | method | `include/core/Shell.h:20` | `src/core/Shell.cpp:92` |
| `Shell::fd` | method | `include/core/Shell.h:21` | `src/core/Shell.cpp:105` |
| `Shell::exited` | method | `include/core/Shell.h:22` | `src/core/Shell.cpp:109` |
| `Shell::MIN_READ_SIZE` | constant | `include/core/Shell.h:24` | in header |

## `include/layers/Terminal.h` / `src/layers/Terminal.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Terminal` | class | `include/layers/Terminal.h:16` | — |
| `Terminal::Terminal(int rows, int cols)` | constructor | `include/layers/Terminal.h:18` | `src/layers/Terminal.cpp:9` |
| `Terminal::Terminal` | copy constructor | `include/layers/Terminal.h:19` | deleted |
| `Terminal::operator=` | copy assignment | `include/layers/Terminal.h:20` | deleted |
| `Terminal::feed` | method | `include/layers/Terminal.h:22` | `src/layers/Terminal.cpp:13` |
| `Terminal::rows` | method | `include/layers/Terminal.h:23` | `src/layers/Terminal.cpp:21` |
| `Terminal::cols` | method | `include/layers/Terminal.h:24` | `src/layers/Terminal.cpp:25` |
| `Terminal::resize` | method | `include/layers/Terminal.h:25` | `src/layers/Terminal.cpp:29` |
| `Terminal::cellAt` | method | `include/layers/Terminal.h:27` | `src/layers/Terminal.cpp:38` |
| `Terminal::cursor` | method | `include/layers/Terminal.h:28` | `src/layers/Terminal.cpp:42` |
| `Terminal::typeText` | method | `include/layers/Terminal.h:30` | `src/layers/Terminal.cpp:47` |
| `Terminal::typeArrow` | method | `include/layers/Terminal.h:31` | `src/layers/Terminal.cpp:52` |
| `Terminal::wheel` | method | `include/layers/Terminal.h:32` | `src/layers/Terminal.cpp:57` |
| `Terminal::mouseReporting` | method | `include/layers/Terminal.h:33` | `src/layers/Terminal.cpp:75` |
| `Terminal::mouseButton` | method | `include/layers/Terminal.h:34` | `src/layers/Terminal.cpp:79` |
| `Terminal::mouseMotion` | method | `include/layers/Terminal.h:35` | `src/layers/Terminal.cpp:88` |
| `Terminal::focus` | method | `include/layers/Terminal.h:36` | `src/layers/Terminal.cpp:103` |
| `Terminal::arrowBytes` | method | `include/layers/Terminal.h:39` | `src/layers/Terminal.cpp:110` |
| `Terminal::mouseReport` | method | `include/layers/Terminal.h:40` | `src/layers/Terminal.cpp:125` |

## `include/values/Tokens.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ControlChar` | enum class | `include/values/Tokens.h:6` | — |
| `PtyDataType` | enum class | `include/values/Tokens.h:15` | — |
| `PtyData` | struct | `include/values/Tokens.h:26` | — |
| `StringIntroducer` | enum class | `include/values/Tokens.h:32` | — |
| `INTERMEDIATE_FIRST` | constant | `include/values/Tokens.h:40` | in header |
| `INTERMEDIATE_LAST` | constant | `include/values/Tokens.h:41` | in header |
| `CSI_PREFIX_FIRST` | constant | `include/values/Tokens.h:43` | in header |
| `CSI_PREFIX_LAST` | constant | `include/values/Tokens.h:44` | in header |
| `CSI_FINAL_FIRST` | constant | `include/values/Tokens.h:45` | in header |
| `CSI_FINAL_LAST` | constant | `include/values/Tokens.h:46` | in header |

## `include/values/Unicode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `REPLACEMENT_CHARACTER` | constant | `include/values/Unicode.h:7` | in header |
| `MAX_CODE_POINT` | constant | `include/values/Unicode.h:8` | in header |
| `SURROGATE_FIRST` | constant | `include/values/Unicode.h:9` | in header |
| `SURROGATE_LAST` | constant | `include/values/Unicode.h:10` | in header |
| `UTF8_ASCII_LAST` | constant | `include/values/Unicode.h:12` | in header |
| `UTF8_CONTINUATION_MASK` | constant | `include/values/Unicode.h:13` | in header |
| `UTF8_CONTINUATION_TAG` | constant | `include/values/Unicode.h:14` | in header |
| `UTF8_CONTINUATION_BITS` | constant | `include/values/Unicode.h:15` | in header |
| `UTF8_TWO_BYTE_MASK` | constant | `include/values/Unicode.h:16` | in header |
| `UTF8_TWO_BYTE_TAG` | constant | `include/values/Unicode.h:17` | in header |
| `UTF8_TWO_BYTE_BITS` | constant | `include/values/Unicode.h:18` | in header |
| `UTF8_THREE_BYTE_MASK` | constant | `include/values/Unicode.h:19` | in header |
| `UTF8_THREE_BYTE_TAG` | constant | `include/values/Unicode.h:20` | in header |
| `UTF8_THREE_BYTE_BITS` | constant | `include/values/Unicode.h:21` | in header |
| `UTF8_FOUR_BYTE_MASK` | constant | `include/values/Unicode.h:22` | in header |
| `UTF8_FOUR_BYTE_TAG` | constant | `include/values/Unicode.h:23` | in header |
| `UTF8_FOUR_BYTE_BITS` | constant | `include/values/Unicode.h:24` | in header |
| `UTF8_BITS_PER_CONTINUATION` | constant | `include/values/Unicode.h:25` | in header |
| `UTF8_TWO_BYTE_FIRST` | constant | `include/values/Unicode.h:27` | in header |
| `UTF8_THREE_BYTE_FIRST` | constant | `include/values/Unicode.h:28` | in header |
| `UTF8_FOUR_BYTE_FIRST` | constant | `include/values/Unicode.h:29` | in header |
| `MAX_COMBINING_MARKS` | constant | `include/values/Unicode.h:31` | in header |
| `WIDE_COLUMNS` | constant | `include/values/Unicode.h:32` | in header |
| `UTF8_LOCALE` | constant | `include/values/Unicode.h:34` | in header |

## `include/parsers/Utf8Codec.h` / `src/parsers/Utf8Codec.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Utf8Codec` | class | `include/parsers/Utf8Codec.h:7` | — |
| `Utf8Codec::decode` | method | `include/parsers/Utf8Codec.h:9` | `src/parsers/Utf8Codec.cpp:8` |
| `Utf8Codec::abort` | method | `include/parsers/Utf8Codec.h:10` | `src/parsers/Utf8Codec.cpp:31` |
| `Utf8Codec::encode` | static method | `include/parsers/Utf8Codec.h:11` | `src/parsers/Utf8Codec.cpp:62` |
| `Utf8Codec::width` | static method | `include/parsers/Utf8Codec.h:12` | `src/parsers/Utf8Codec.cpp:94` |
| `Utf8Codec::start` | method | `include/parsers/Utf8Codec.h:15` | `src/parsers/Utf8Codec.cpp:39` |

## `include/layers/Viewport.h` / `src/layers/Viewport.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Viewport` | class | `include/layers/Viewport.h:12` | — |
| `Viewport::Viewport(const RenderGrid &grid)` | constructor | `include/layers/Viewport.h:14` | `src/layers/Viewport.cpp:3` |
| `Viewport::Viewport` | copy constructor | `include/layers/Viewport.h:15` | deleted |
| `Viewport::operator=` | copy assignment | `include/layers/Viewport.h:16` | deleted |
| `Viewport::cellAt` | method | `include/layers/Viewport.h:18` | `src/layers/Viewport.cpp:37` |
| `Viewport::cursor` | method | `include/layers/Viewport.h:19` | `src/layers/Viewport.cpp:48` |
| `Viewport::scroll` | method | `include/layers/Viewport.h:20` | `src/layers/Viewport.cpp:65` |
| `Viewport::scrollToBottom` | method | `include/layers/Viewport.h:21` | `src/layers/Viewport.cpp:89` |
| `Viewport::update` | method | `include/layers/Viewport.h:22` | `src/layers/Viewport.cpp:93` |
| `Viewport::followsBottom` | method | `include/layers/Viewport.h:25` | `src/layers/Viewport.cpp:7` |
| `Viewport::rows` | method | `include/layers/Viewport.h:26` | `src/layers/Viewport.cpp:15` |

## `include/gui/wxTerminal.h` / `src/gui/wxTerminal.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `wxTerminal` | class | `include/gui/wxTerminal.h:15` | — |
| `wxTerminal::wxTerminal` | constructor | `include/gui/wxTerminal.h:17` | `src/gui/wxTerminal.cpp:17` |
| `wxTerminal::~wxTerminal` | destructor | `include/gui/wxTerminal.h:18` | `src/gui/wxTerminal.cpp:49` |
| `wxTerminal::OnReadWaiting` | override | `include/gui/wxTerminal.h:20` | `src/gui/wxTerminal.cpp:54` |
| `wxTerminal::OnWriteWaiting` | override | `include/gui/wxTerminal.h:21` | inline (empty) |
| `wxTerminal::OnExceptionWaiting` | override | `include/gui/wxTerminal.h:22` | `src/gui/wxTerminal.cpp:72` |
| `wxTerminal::render` | method | `include/gui/wxTerminal.h:24` | `src/gui/wxTerminal.cpp:85` |
| `wxTerminal::processKeyPress` | method | `include/gui/wxTerminal.h:25` | `src/gui/wxTerminal.cpp:154` |
| `wxTerminal::onResize` | method | `include/gui/wxTerminal.h:26` | `src/gui/wxTerminal.cpp:188` |
| `wxTerminal::onMouseWheel` | method | `include/gui/wxTerminal.h:27` | `src/gui/wxTerminal.cpp:193` |
| `wxTerminal::onMouseButton` | method | `include/gui/wxTerminal.h:28` | `src/gui/wxTerminal.cpp:211` |
| `wxTerminal::onMouseMotion` | method | `include/gui/wxTerminal.h:29` | `src/gui/wxTerminal.cpp:245` |
| `wxTerminal::onFocus` | method | `include/gui/wxTerminal.h:30` | `src/gui/wxTerminal.cpp:262` |
| `wxTerminal::setColors` | method | `include/gui/wxTerminal.h:32` | `src/gui/wxTerminal.cpp:278` |
| `wxTerminal::setFont` | method | `include/gui/wxTerminal.h:33` | `src/gui/wxTerminal.cpp:285` |
| `wxTerminal::onShellExit` | method | `include/gui/wxTerminal.h:36` | `src/gui/wxTerminal.cpp:76` |
| `wxTerminal::fitGridToWindow` | method | `include/gui/wxTerminal.h:37` | `src/gui/wxTerminal.cpp:306` |
| `wxTerminal::pointerAt` | method | `include/gui/wxTerminal.h:38` | `src/gui/wxTerminal.cpp:267` |
| `wxTerminal::colour` | method | `include/gui/wxTerminal.h:40` | `src/gui/wxTerminal.cpp:326` |
| `wxTerminal::glyph` | method | `include/gui/wxTerminal.h:39` | `src/gui/wxTerminal.cpp:318` |
| `wxTerminal::fontFor` | method | `include/gui/wxTerminal.h:41` | `src/gui/wxTerminal.cpp:356` |
