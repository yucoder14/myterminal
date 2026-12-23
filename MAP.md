# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on.
Line numbers are a snapshot: update this file whenever code moves (see `CLAUDE.md`).

| Header | Source |
|---|---|
| `include/values/Cell.h` | header only |
| `include/values/Color.h` | header only |
| `include/values/ColorFormat.h` | header only |
| `include/values/Constants.h` | header only |
| `include/layers/CsiHandlers.h` | header only |
| `include/values/DeviceReport.h` | header only |
| `include/values/EraseMode.h` | header only |
| `include/values/EscapeCommand.h` | header only |
| `include/layers/Grid.h` | `src/layers/Grid.cpp` |
| `include/layers/LineBuffer.h` | `src/layers/LineBuffer.cpp` |
| `include/values/MouseButton.h` | header only |
| `include/values/MouseTracking.h` | header only |
| `include/gui/MyApp.h` | `src/gui/MyApp.cpp` |
| `include/gui/MyFrame.h` | `src/gui/MyFrame.cpp` |
| `include/values/Palette.h` | header only |
| `include/parsers/ParsedAnsi.h` | `src/parsers/ParsedAnsi.cpp` |
| `include/values/PrivateMode.h` | header only |
| `include/values/PtyData.h` | header only |
| `include/parsers/PtyParser.h` | `src/parsers/PtyParser.cpp` |
| `include/layers/RenderGrid.h` | `src/layers/RenderGrid.cpp` |
| `include/values/Rgb.h` | header only |
| `include/layers/Screen.h` | `src/layers/Screen.cpp` |
| `include/values/Setting.h` | header only |
| `include/values/SgrCode.h` | header only |
| `include/core/Shell.h` | `src/core/Shell.cpp` |
| `include/values/StringIntroducer.h` | header only |
| `include/values/Style.h` | header only |
| `include/layers/TokenHandlers.h` | header only |
| `include/gui/wxTerminal.h` | `src/gui/wxTerminal.cpp` |

## `include/values/Cell.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Cell` | struct | `include/values/Cell.h:6` | — |

## `include/values/Color.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ColorKind` | enum class | `include/values/Color.h:4` | — |
| `Color` | struct | `include/values/Color.h:10` | — |
| `operator==(const Color &, const Color &)` | function | `include/values/Color.h:18` | in header |
| `operator!=(const Color &, const Color &)` | function | `include/values/Color.h:22` | in header |

## `include/values/ColorFormat.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ColorFormat` | enum class | `include/values/ColorFormat.h:4` | — |

## `include/values/Constants.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ARROW_UP` | constant | `include/values/Constants.h:6` | in header |
| `ARROW_DOWN` | constant | `include/values/Constants.h:7` | in header |
| `ARROW_RIGHT` | constant | `include/values/Constants.h:8` | in header |
| `ARROW_LEFT` | constant | `include/values/Constants.h:9` | in header |
| `APP_ARROW_UP` | constant | `include/values/Constants.h:11` | in header |
| `APP_ARROW_DOWN` | constant | `include/values/Constants.h:12` | in header |
| `APP_ARROW_RIGHT` | constant | `include/values/Constants.h:13` | in header |
| `APP_ARROW_LEFT` | constant | `include/values/Constants.h:14` | in header |
| `CSI` | constant | `include/values/Constants.h:16` | in header |
| `REPLY_SEPARATOR` | constant | `include/values/Constants.h:17` | in header |
| `CURSOR_REPORT_FINAL` | constant | `include/values/Constants.h:18` | in header |
| `DEVICE_STATUS_REQUEST` | constant | `include/values/Constants.h:19` | in header |
| `DEVICE_ATTRIBUTES_REQUEST` | constant | `include/values/Constants.h:20` | in header |
| `SECONDARY_ATTRIBUTES_PREFIX` | constant | `include/values/Constants.h:21` | in header |
| `STATUS_OK_REPLY` | constant | `include/values/Constants.h:22` | in header |
| `PRIMARY_ATTRIBUTES_REPLY` | constant | `include/values/Constants.h:23` | in header |
| `SECONDARY_ATTRIBUTES_REPLY` | constant | `include/values/Constants.h:24` | in header |
| `FOCUS_IN` | constant | `include/values/Constants.h:26` | in header |
| `FOCUS_OUT` | constant | `include/values/Constants.h:27` | in header |
| `MOUSE_SGR_PREFIX` | constant | `include/values/Constants.h:29` | in header |
| `MOUSE_LEGACY_PREFIX` | constant | `include/values/Constants.h:30` | in header |
| `MOUSE_SGR_PRESS` | constant | `include/values/Constants.h:31` | in header |
| `MOUSE_SGR_RELEASE` | constant | `include/values/Constants.h:32` | in header |
| `MOUSE_SHIFT` | constant | `include/values/Constants.h:33` | in header |
| `MOUSE_ALT` | constant | `include/values/Constants.h:34` | in header |
| `MOUSE_CONTROL` | constant | `include/values/Constants.h:35` | in header |
| `MOUSE_MOTION_FLAG` | constant | `include/values/Constants.h:36` | in header |
| `MOUSE_LEGACY_OFFSET` | constant | `include/values/Constants.h:37` | in header |
| `MOUSE_LEGACY_LAST` | constant | `include/values/Constants.h:38` | in header |
| `TERM_TYPE` | constant | `include/values/Constants.h:40` | in header |
| `CONTROL_MASK` | constant | `include/values/Constants.h:42` | in header |
| `INTERMEDIATE_FIRST` | constant | `include/values/Constants.h:44` | in header |
| `INTERMEDIATE_LAST` | constant | `include/values/Constants.h:45` | in header |
| `CSI_PREFIX_FIRST` | constant | `include/values/Constants.h:47` | in header |
| `CSI_PREFIX_LAST` | constant | `include/values/Constants.h:48` | in header |
| `CSI_FINAL_FIRST` | constant | `include/values/Constants.h:49` | in header |
| `CSI_FINAL_LAST` | constant | `include/values/Constants.h:50` | in header |
| `FOREGROUND_FIRST` | constant | `include/values/Constants.h:52` | in header |
| `BACKGROUND_FIRST` | constant | `include/values/Constants.h:53` | in header |
| `BRIGHT_FOREGROUND_FIRST` | constant | `include/values/Constants.h:54` | in header |
| `BRIGHT_BACKGROUND_FIRST` | constant | `include/values/Constants.h:55` | in header |
| `BASIC_COLOR_COUNT` | constant | `include/values/Constants.h:56` | in header |
| `COLOR_CUBE_FIRST` | constant | `include/values/Constants.h:58` | in header |
| `COLOR_CUBE_SIDE` | constant | `include/values/Constants.h:59` | in header |
| `GRAYSCALE_FIRST` | constant | `include/values/Constants.h:60` | in header |
| `GRAYSCALE_BASE` | constant | `include/values/Constants.h:61` | in header |
| `GRAYSCALE_STEP` | constant | `include/values/Constants.h:62` | in header |
| `COLOR_CUBE_BASE` | constant | `include/values/Constants.h:63` | in header |
| `COLOR_CUBE_STEP` | constant | `include/values/Constants.h:64` | in header |

## `include/layers/CsiHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `CsiHandler` | type alias | `include/layers/CsiHandlers.h:9` | — |
| `CSI_HANDLERS` | constant | `include/layers/CsiHandlers.h:11` | in header |

## `include/values/DeviceReport.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `DeviceReport` | enum class | `include/values/DeviceReport.h:4` | — |

## `include/values/EraseMode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `EraseMode` | enum class | `include/values/EraseMode.h:4` | — |

## `include/values/EscapeCommand.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `EscapeCommand` | enum class | `include/values/EscapeCommand.h:4` | — |

## `include/layers/Grid.h` / `src/layers/Grid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Grid` | class | `include/layers/Grid.h:10` | — |
| `Grid::Grid` | constructor | `include/layers/Grid.h:12` | `src/layers/Grid.cpp:5` |
| `Grid::putChar` | override | `include/layers/Grid.h:14` | `src/layers/Grid.cpp:33` |
| `Grid::lineFeed` | override | `include/layers/Grid.h:15` | `src/layers/Grid.cpp:48` |
| `Grid::reverseIndex` | override | `include/layers/Grid.h:16` | `src/layers/Grid.cpp:57` |
| `Grid::carriageReturn` | override | `include/layers/Grid.h:17` | `src/layers/Grid.cpp:66` |
| `Grid::backspace` | override | `include/layers/Grid.h:18` | `src/layers/Grid.cpp:71` |
| `Grid::moveCursor` | override | `include/layers/Grid.h:19` | `src/layers/Grid.cpp:76` |
| `Grid::eraseInLine` | override | `include/layers/Grid.h:20` | `src/layers/Grid.cpp:82` |
| `Grid::eraseInDisplay` | override | `include/layers/Grid.h:21` | `src/layers/Grid.cpp:98` |
| `Grid::deleteChars` | override | `include/layers/Grid.h:22` | `src/layers/Grid.cpp:123` |
| `Grid::insertChars` | override | `include/layers/Grid.h:23` | `src/layers/Grid.cpp:130` |
| `Grid::eraseChars` | override | `include/layers/Grid.h:24` | `src/layers/Grid.cpp:137` |
| `Grid::setScrollRegion` | override | `include/layers/Grid.h:25` | `src/layers/Grid.cpp:142` |
| `Grid::insertRows` | override | `include/layers/Grid.h:26` | `src/layers/Grid.cpp:153` |
| `Grid::deleteRows` | override | `include/layers/Grid.h:27` | `src/layers/Grid.cpp:162` |
| `Grid::scrollRegionUp` | override | `include/layers/Grid.h:28` | `src/layers/Grid.cpp:171` |
| `Grid::scrollRegionDown` | override | `include/layers/Grid.h:29` | `src/layers/Grid.cpp:175` |
| `Grid::cellAt` | override | `include/layers/Grid.h:31` | `src/layers/Grid.cpp:179` |
| `Grid::cursor` | override | `include/layers/Grid.h:32` | `src/layers/Grid.cpp:187` |
| `Grid::resize` | override | `include/layers/Grid.h:33` | `src/layers/Grid.cpp:192` |
| `Grid::rowCount` | override | `include/layers/Grid.h:34` | `src/layers/Grid.cpp:208` |
| `Grid::regionCount` | method | `include/layers/Grid.h:37` | `src/layers/Grid.cpp:10` |
| `Grid::shiftUp` | method | `include/layers/Grid.h:38` | `src/layers/Grid.cpp:14` |
| `Grid::shiftDown` | method | `include/layers/Grid.h:39` | `src/layers/Grid.cpp:20` |
| `Grid::clearRow` | method | `include/layers/Grid.h:40` | `src/layers/Grid.cpp:26` |

## `include/layers/LineBuffer.h` / `src/layers/LineBuffer.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `LineBuffer` | class | `include/layers/LineBuffer.h:12` | — |
| `LineBuffer::LineBuffer` | constructor | `include/layers/LineBuffer.h:14` | `src/layers/LineBuffer.cpp:5` |
| `LineBuffer::putChar` | override | `include/layers/LineBuffer.h:16` | `src/layers/LineBuffer.cpp:119` |
| `LineBuffer::lineFeed` | override | `include/layers/LineBuffer.h:17` | `src/layers/LineBuffer.cpp:133` |
| `LineBuffer::reverseIndex` | override | `include/layers/LineBuffer.h:18` | `src/layers/LineBuffer.cpp:150` |
| `LineBuffer::carriageReturn` | override | `include/layers/LineBuffer.h:19` | `src/layers/LineBuffer.cpp:161` |
| `LineBuffer::backspace` | override | `include/layers/LineBuffer.h:20` | `src/layers/LineBuffer.cpp:167` |
| `LineBuffer::moveCursor` | override | `include/layers/LineBuffer.h:21` | `src/layers/LineBuffer.cpp:176` |
| `LineBuffer::eraseInLine` | override | `include/layers/LineBuffer.h:22` | `src/layers/LineBuffer.cpp:196` |
| `LineBuffer::eraseInDisplay` | override | `include/layers/LineBuffer.h:23` | `src/layers/LineBuffer.cpp:232` |
| `LineBuffer::deleteChars` | override | `include/layers/LineBuffer.h:24` | `src/layers/LineBuffer.cpp:291` |
| `LineBuffer::insertChars` | override | `include/layers/LineBuffer.h:25` | `src/layers/LineBuffer.cpp:311` |
| `LineBuffer::eraseChars` | override | `include/layers/LineBuffer.h:26` | `src/layers/LineBuffer.cpp:333` |
| `LineBuffer::setScrollRegion` | override | `include/layers/LineBuffer.h:27` | `src/layers/LineBuffer.cpp:341` |
| `LineBuffer::insertRows` | override | `include/layers/LineBuffer.h:28` | `src/layers/LineBuffer.cpp:348` |
| `LineBuffer::deleteRows` | override | `include/layers/LineBuffer.h:29` | `src/layers/LineBuffer.cpp:351` |
| `LineBuffer::scrollRegionUp` | override | `include/layers/LineBuffer.h:30` | `src/layers/LineBuffer.cpp:354` |
| `LineBuffer::scrollRegionDown` | override | `include/layers/LineBuffer.h:31` | `src/layers/LineBuffer.cpp:357` |
| `LineBuffer::cellAt` | override | `include/layers/LineBuffer.h:33` | `src/layers/LineBuffer.cpp:360` |
| `LineBuffer::cursor` | override | `include/layers/LineBuffer.h:34` | `src/layers/LineBuffer.cpp:383` |
| `LineBuffer::resize` | override | `include/layers/LineBuffer.h:35` | `src/layers/LineBuffer.cpp:415` |
| `LineBuffer::rowCount` | override | `include/layers/LineBuffer.h:36` | `src/layers/LineBuffer.cpp:397` |
| `LineBuffer::viewCursor` | method | `include/layers/LineBuffer.h:38` | `src/layers/LineBuffer.cpp:401` |
| `LineBuffer::scrollView` | method | `include/layers/LineBuffer.h:39` | `src/layers/LineBuffer.cpp:428` |
| `LineBuffer::scrollViewToBottom` | method | `include/layers/LineBuffer.h:40` | `src/layers/LineBuffer.cpp:463` |
| `LineBuffer::Row` | type alias | `include/layers/LineBuffer.h:43` | — |
| `LineBuffer::pendingWrapActive` | method | `include/layers/LineBuffer.h:45` | `src/layers/LineBuffer.cpp:9` |
| `LineBuffer::cursorSegment` | method | `include/layers/LineBuffer.h:46` | `src/layers/LineBuffer.cpp:13` |
| `LineBuffer::cursorColumn` | method | `include/layers/LineBuffer.h:47` | `src/layers/LineBuffer.cpp:20` |
| `LineBuffer::contentRows` | method | `include/layers/LineBuffer.h:48` | `src/layers/LineBuffer.cpp:27` |
| `LineBuffer::lineRows` | method | `include/layers/LineBuffer.h:49` | `src/layers/LineBuffer.cpp:32` |
| `LineBuffer::layout` | method | `include/layers/LineBuffer.h:50` | `src/layers/LineBuffer.cpp:40` |
| `LineBuffer::viewport` | method | `include/layers/LineBuffer.h:51` | `src/layers/LineBuffer.cpp:66` |
| `LineBuffer::followsBottom` | method | `include/layers/LineBuffer.h:52` | `src/layers/LineBuffer.cpp:58` |
| `LineBuffer::markDirty` | method | `include/layers/LineBuffer.h:53` | `src/layers/LineBuffer.cpp:89` |
| `LineBuffer::blankRange` | method | `include/layers/LineBuffer.h:54` | `src/layers/LineBuffer.cpp:94` |
| `LineBuffer::appendEmptyLines` | method | `include/layers/LineBuffer.h:55` | `src/layers/LineBuffer.cpp:106` |

## `include/values/MouseButton.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MouseButton` | enum class | `include/values/MouseButton.h:4` | — |

## `include/values/MouseTracking.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MouseTracking` | enum class | `include/values/MouseTracking.h:4` | — |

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

## `include/values/Palette.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ANSI_PALETTE` | constant | `include/values/Palette.h:8` | in header |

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

## `include/values/PrivateMode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `PrivateMode` | enum class | `include/values/PrivateMode.h:4` | — |

## `include/values/PtyData.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ControlChar` | enum class | `include/values/PtyData.h:6` | — |
| `PtyDataType` | enum class | `include/values/PtyData.h:15` | — |
| `PtyData` | struct | `include/values/PtyData.h:26` | — |

## `include/parsers/PtyParser.h` / `src/parsers/PtyParser.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `PtyParser` | class | `include/parsers/PtyParser.h:10` | — |
| `PtyParser::parse(char b)` | method | `include/parsers/PtyParser.h:12` | `src/parsers/PtyParser.cpp:19` |
| `PtyParser::parse(const std::vector<char> &bytes)` | method | `include/parsers/PtyParser.h:13` | `src/parsers/PtyParser.cpp:91` |
| `PtyParser::startsString` | static method | `include/parsers/PtyParser.h:16` | `src/parsers/PtyParser.cpp:6` |

## `include/layers/RenderGrid.h` / `src/layers/RenderGrid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `RenderGrid` | class | `include/layers/RenderGrid.h:18` | — |
| `RenderGrid::RenderGrid(int rows, int cols)` | constructor | `include/layers/RenderGrid.h:20` | `src/layers/RenderGrid.cpp:15` |
| `RenderGrid::RenderGrid` | copy constructor | `include/layers/RenderGrid.h:21` | deleted |
| `RenderGrid::operator=` | copy assignment | `include/layers/RenderGrid.h:22` | deleted |
| `RenderGrid::getHeight` | method | `include/layers/RenderGrid.h:24` | `src/layers/RenderGrid.cpp:20` |
| `RenderGrid::getWidth` | method | `include/layers/RenderGrid.h:25` | `src/layers/RenderGrid.cpp:24` |
| `RenderGrid::altScreenActive` | method | `include/layers/RenderGrid.h:28` | `src/layers/RenderGrid.cpp:40` |
| `RenderGrid::appCursorKeys` | method | `include/layers/RenderGrid.h:29` | `src/layers/RenderGrid.cpp:44` |
| `RenderGrid::cursorVisible` | method | `include/layers/RenderGrid.h:30` | `src/layers/RenderGrid.cpp:48` |
| `RenderGrid::mouseTracking` | method | `include/layers/RenderGrid.h:31` | `src/layers/RenderGrid.cpp:52` |
| `RenderGrid::mouseSgr` | method | `include/layers/RenderGrid.h:32` | `src/layers/RenderGrid.cpp:56` |
| `RenderGrid::focusEvents` | method | `include/layers/RenderGrid.h:33` | `src/layers/RenderGrid.cpp:60` |
| `RenderGrid::takeReplies` | method | `include/layers/RenderGrid.h:34` | `src/layers/RenderGrid.cpp:64` |
| `RenderGrid::getActiveScreen` | method | `include/layers/RenderGrid.h:26` | `src/layers/RenderGrid.cpp:28` |
| `RenderGrid::viewCursor` | method | `include/layers/RenderGrid.h:27` | `src/layers/RenderGrid.cpp:32` |
| `RenderGrid::formatRawData` | method | `include/layers/RenderGrid.h:36` | `src/layers/RenderGrid.cpp:70` |
| `RenderGrid::resize` | method | `include/layers/RenderGrid.h:37` | `src/layers/RenderGrid.cpp:77` |
| `RenderGrid::scrollView` | method | `include/layers/RenderGrid.h:38` | `src/layers/RenderGrid.cpp:85` |
| `RenderGrid::scrollViewToBottom` | method | `include/layers/RenderGrid.h:39` | `src/layers/RenderGrid.cpp:91` |
| `RenderGrid::applyToken` | method | `include/layers/RenderGrid.h:42` | `src/layers/RenderGrid.cpp:97` |
| `RenderGrid::applyAnsi` | method | `include/layers/RenderGrid.h:43` | `src/layers/RenderGrid.cpp:113` |
| `RenderGrid::answerRequest` | method | `include/layers/RenderGrid.h:44` | `src/layers/RenderGrid.cpp:142` |
| `RenderGrid::reportStatus` | method | `include/layers/RenderGrid.h:45` | `src/layers/RenderGrid.cpp:154` |
| `RenderGrid::reportAttributes` | method | `include/layers/RenderGrid.h:46` | `src/layers/RenderGrid.cpp:174` |
| `RenderGrid::setPrivateMode` | method | `include/layers/RenderGrid.h:47` | `src/layers/RenderGrid.cpp:185` |
| `RenderGrid::unsetPrivateMode` | method | `include/layers/RenderGrid.h:48` | `src/layers/RenderGrid.cpp:223` |
| `RenderGrid::enterAltScreen` | method | `include/layers/RenderGrid.h:49` | `src/layers/RenderGrid.cpp:258` |
| `RenderGrid::saveOrRestorePen` | method | `include/layers/RenderGrid.h:50` | `src/layers/RenderGrid.cpp:269` |
| `RenderGrid::savedPen` | method | `include/layers/RenderGrid.h:51` | `src/layers/RenderGrid.cpp:286` |
| `RenderGrid::applyPen` | method | `include/layers/RenderGrid.h:52` | `src/layers/RenderGrid.cpp:290` |
| `RenderGrid::selectGraphicRendition` | method | `include/layers/RenderGrid.h:53` | `src/layers/RenderGrid.cpp:295` |
| `RenderGrid::readExtendedColor` | method | `include/layers/RenderGrid.h:54` | `src/layers/RenderGrid.cpp:386` |

## `include/values/Rgb.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Rgb` | struct | `include/values/Rgb.h:4` | — |

## `include/layers/Screen.h` / `src/layers/Screen.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Screen` | class | `include/layers/Screen.h:12` | — |
| `Screen::~Screen` | destructor | `include/layers/Screen.h:14` | defaulted |
| `Screen::putChar` | pure virtual | `include/layers/Screen.h:16` | overridden in `LineBuffer`, `Grid` |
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
| `Screen::setPen` | method | `include/layers/Screen.h:38` | `src/layers/Screen.cpp:5` |
| `Screen::onPrintable` | method | `include/layers/Screen.h:40` | `src/layers/Screen.cpp:19` |
| `Screen::onBackspace` | method | `include/layers/Screen.h:41` | `src/layers/Screen.cpp:23` |
| `Screen::onTab` | method | `include/layers/Screen.h:42` | `src/layers/Screen.cpp:27` |
| `Screen::onCarriageReturn` | method | `include/layers/Screen.h:43` | `src/layers/Screen.cpp:33` |
| `Screen::onNewline` | method | `include/layers/Screen.h:44` | `src/layers/Screen.cpp:37` |
| `Screen::onEscape` | method | `include/layers/Screen.h:45` | `src/layers/Screen.cpp:41` |
| `Screen::cursorUp` | method | `include/layers/Screen.h:47` | `src/layers/Screen.cpp:67` |
| `Screen::cursorDown` | method | `include/layers/Screen.h:48` | `src/layers/Screen.cpp:73` |
| `Screen::cursorForward` | method | `include/layers/Screen.h:49` | `src/layers/Screen.cpp:79` |
| `Screen::cursorBackward` | method | `include/layers/Screen.h:50` | `src/layers/Screen.cpp:85` |
| `Screen::cursorToColumn` | method | `include/layers/Screen.h:51` | `src/layers/Screen.cpp:91` |
| `Screen::cursorToRow` | method | `include/layers/Screen.h:52` | `src/layers/Screen.cpp:97` |
| `Screen::cursorToPosition` | method | `include/layers/Screen.h:53` | `src/layers/Screen.cpp:103` |
| `Screen::eraseDisplay` | method | `include/layers/Screen.h:54` | `src/layers/Screen.cpp:107` |
| `Screen::eraseLine` | method | `include/layers/Screen.h:55` | `src/layers/Screen.cpp:111` |
| `Screen::deleteCharacters` | method | `include/layers/Screen.h:56` | `src/layers/Screen.cpp:115` |
| `Screen::insertCharacters` | method | `include/layers/Screen.h:57` | `src/layers/Screen.cpp:119` |
| `Screen::eraseCharacters` | method | `include/layers/Screen.h:58` | `src/layers/Screen.cpp:123` |
| `Screen::setMargins` | method | `include/layers/Screen.h:59` | `src/layers/Screen.cpp:127` |
| `Screen::insertLines` | method | `include/layers/Screen.h:60` | `src/layers/Screen.cpp:132` |
| `Screen::deleteLines` | method | `include/layers/Screen.h:61` | `src/layers/Screen.cpp:136` |
| `Screen::scrollContentUp` | method | `include/layers/Screen.h:62` | `src/layers/Screen.cpp:140` |
| `Screen::scrollContentDown` | method | `include/layers/Screen.h:63` | `src/layers/Screen.cpp:144` |
| `Screen::getPen` | method | `include/layers/Screen.h:66` | `src/layers/Screen.cpp:9` |
| `Screen::blankCell` | method | `include/layers/Screen.h:67` | `src/layers/Screen.cpp:13` |

## `include/values/Setting.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Setting` | struct | `include/values/Setting.h:8` | — |
| `Setting::Fonts` | nested struct | `include/values/Setting.h:9` | — |

## `include/values/SgrCode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `SgrCode` | enum class | `include/values/SgrCode.h:4` | — |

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

## `include/values/StringIntroducer.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `StringIntroducer` | enum class | `include/values/StringIntroducer.h:4` | — |

## `include/values/Style.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Style` | struct | `include/values/Style.h:6` | — |
| `operator==(const Style &, const Style &)` | function | `include/values/Style.h:18` | in header |
| `operator!=(const Style &, const Style &)` | function | `include/values/Style.h:24` | in header |

## `include/layers/TokenHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `TokenHandler` | type alias | `include/layers/TokenHandlers.h:9` | — |
| `TOKEN_HANDLERS` | constant | `include/layers/TokenHandlers.h:11` | in header |

## `include/gui/wxTerminal.h` / `src/gui/wxTerminal.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `wxTerminal` | class | `include/gui/wxTerminal.h:20` | — |
| `wxTerminal::wxTerminal` | constructor | `include/gui/wxTerminal.h:22` | `src/gui/wxTerminal.cpp:18` |
| `wxTerminal::~wxTerminal` | destructor | `include/gui/wxTerminal.h:23` | `src/gui/wxTerminal.cpp:50` |
| `wxTerminal::OnReadWaiting` | override | `include/gui/wxTerminal.h:25` | `src/gui/wxTerminal.cpp:55` |
| `wxTerminal::OnWriteWaiting` | override | `include/gui/wxTerminal.h:26` | inline (empty) |
| `wxTerminal::OnExceptionWaiting` | override | `include/gui/wxTerminal.h:27` | `src/gui/wxTerminal.cpp:76` |
| `wxTerminal::render` | method | `include/gui/wxTerminal.h:29` | `src/gui/wxTerminal.cpp:89` |
| `wxTerminal::processKeyPress` | method | `include/gui/wxTerminal.h:30` | `src/gui/wxTerminal.cpp:158` |
| `wxTerminal::onResize` | method | `include/gui/wxTerminal.h:31` | `src/gui/wxTerminal.cpp:194` |
| `wxTerminal::onMouseWheel` | method | `include/gui/wxTerminal.h:32` | `src/gui/wxTerminal.cpp:199` |
| `wxTerminal::onMouseButton` | method | `include/gui/wxTerminal.h:33` | `src/gui/wxTerminal.cpp:234` |
| `wxTerminal::onMouseMotion` | method | `include/gui/wxTerminal.h:34` | `src/gui/wxTerminal.cpp:269` |
| `wxTerminal::onFocus` | method | `include/gui/wxTerminal.h:35` | `src/gui/wxTerminal.cpp:297` |
| `wxTerminal::setColors` | method | `include/gui/wxTerminal.h:37` | `src/gui/wxTerminal.cpp:359` |
| `wxTerminal::setFont` | method | `include/gui/wxTerminal.h:38` | `src/gui/wxTerminal.cpp:366` |
| `wxTerminal::onShellExit` | method | `include/gui/wxTerminal.h:41` | `src/gui/wxTerminal.cpp:80` |
| `wxTerminal::fitGridToWindow` | method | `include/gui/wxTerminal.h:42` | `src/gui/wxTerminal.cpp:387` |
| `wxTerminal::writeReplies` | method | `include/gui/wxTerminal.h:43` | `src/gui/wxTerminal.cpp:352` |
| `wxTerminal::cellAtPointer` | method | `include/gui/wxTerminal.h:44` | `src/gui/wxTerminal.cpp:304` |
| `wxTerminal::reportMouse` | method | `include/gui/wxTerminal.h:45` | `src/gui/wxTerminal.cpp:310` |
| `wxTerminal::colour` | method | `include/gui/wxTerminal.h:46` | `src/gui/wxTerminal.cpp:400` |
| `wxTerminal::fontFor` | method | `include/gui/wxTerminal.h:47` | `src/gui/wxTerminal.cpp:430` |
