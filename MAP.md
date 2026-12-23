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
| `include/values/EraseMode.h` | header only |
| `include/values/EscapeCommand.h` | header only |
| `include/layers/Grid.h` | `src/layers/Grid.cpp` |
| `include/layers/LineBuffer.h` | `src/layers/LineBuffer.cpp` |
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
| `TERM_TYPE` | constant | `include/values/Constants.h:16` | in header |
| `CONTROL_MASK` | constant | `include/values/Constants.h:18` | in header |
| `ESC_INTERMEDIATE_FIRST` | constant | `include/values/Constants.h:20` | in header |
| `ESC_INTERMEDIATE_LAST` | constant | `include/values/Constants.h:21` | in header |
| `FOREGROUND_FIRST` | constant | `include/values/Constants.h:23` | in header |
| `BACKGROUND_FIRST` | constant | `include/values/Constants.h:24` | in header |
| `BRIGHT_FOREGROUND_FIRST` | constant | `include/values/Constants.h:25` | in header |
| `BRIGHT_BACKGROUND_FIRST` | constant | `include/values/Constants.h:26` | in header |
| `BASIC_COLOR_COUNT` | constant | `include/values/Constants.h:27` | in header |
| `COLOR_CUBE_FIRST` | constant | `include/values/Constants.h:29` | in header |
| `COLOR_CUBE_SIDE` | constant | `include/values/Constants.h:30` | in header |
| `GRAYSCALE_FIRST` | constant | `include/values/Constants.h:31` | in header |
| `GRAYSCALE_BASE` | constant | `include/values/Constants.h:32` | in header |
| `GRAYSCALE_STEP` | constant | `include/values/Constants.h:33` | in header |
| `COLOR_CUBE_BASE` | constant | `include/values/Constants.h:34` | in header |
| `COLOR_CUBE_STEP` | constant | `include/values/Constants.h:35` | in header |

## `include/layers/CsiHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `CsiHandler` | type alias | `include/layers/CsiHandlers.h:9` | — |
| `CSI_HANDLERS` | constant | `include/layers/CsiHandlers.h:11` | in header |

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
| `Grid::putChar` | override | `include/layers/Grid.h:14` | `src/layers/Grid.cpp:27` |
| `Grid::lineFeed` | override | `include/layers/Grid.h:15` | `src/layers/Grid.cpp:42` |
| `Grid::reverseIndex` | override | `include/layers/Grid.h:16` | `src/layers/Grid.cpp:51` |
| `Grid::carriageReturn` | override | `include/layers/Grid.h:17` | `src/layers/Grid.cpp:60` |
| `Grid::backspace` | override | `include/layers/Grid.h:18` | `src/layers/Grid.cpp:65` |
| `Grid::moveCursor` | override | `include/layers/Grid.h:19` | `src/layers/Grid.cpp:70` |
| `Grid::eraseInLine` | override | `include/layers/Grid.h:20` | `src/layers/Grid.cpp:76` |
| `Grid::eraseInDisplay` | override | `include/layers/Grid.h:21` | `src/layers/Grid.cpp:92` |
| `Grid::deleteChars` | override | `include/layers/Grid.h:22` | `src/layers/Grid.cpp:117` |
| `Grid::cellAt` | override | `include/layers/Grid.h:24` | `src/layers/Grid.cpp:124` |
| `Grid::cursor` | override | `include/layers/Grid.h:25` | `src/layers/Grid.cpp:132` |
| `Grid::resize` | override | `include/layers/Grid.h:26` | `src/layers/Grid.cpp:137` |
| `Grid::scrollUp` | method | `include/layers/Grid.h:29` | `src/layers/Grid.cpp:10` |
| `Grid::scrollDown` | method | `include/layers/Grid.h:30` | `src/layers/Grid.cpp:15` |
| `Grid::clearRow` | method | `include/layers/Grid.h:31` | `src/layers/Grid.cpp:20` |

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
| `LineBuffer::cellAt` | override | `include/layers/LineBuffer.h:26` | `src/layers/LineBuffer.cpp:311` |
| `LineBuffer::cursor` | override | `include/layers/LineBuffer.h:27` | `src/layers/LineBuffer.cpp:334` |
| `LineBuffer::resize` | override | `include/layers/LineBuffer.h:28` | `src/layers/LineBuffer.cpp:362` |
| `LineBuffer::viewCursor` | method | `include/layers/LineBuffer.h:30` | `src/layers/LineBuffer.cpp:348` |
| `LineBuffer::scrollView` | method | `include/layers/LineBuffer.h:31` | `src/layers/LineBuffer.cpp:375` |
| `LineBuffer::scrollViewToBottom` | method | `include/layers/LineBuffer.h:32` | `src/layers/LineBuffer.cpp:410` |
| `LineBuffer::Row` | type alias | `include/layers/LineBuffer.h:35` | — |
| `LineBuffer::pendingWrapActive` | method | `include/layers/LineBuffer.h:37` | `src/layers/LineBuffer.cpp:9` |
| `LineBuffer::cursorSegment` | method | `include/layers/LineBuffer.h:38` | `src/layers/LineBuffer.cpp:13` |
| `LineBuffer::cursorColumn` | method | `include/layers/LineBuffer.h:39` | `src/layers/LineBuffer.cpp:20` |
| `LineBuffer::contentRows` | method | `include/layers/LineBuffer.h:40` | `src/layers/LineBuffer.cpp:27` |
| `LineBuffer::lineRows` | method | `include/layers/LineBuffer.h:41` | `src/layers/LineBuffer.cpp:32` |
| `LineBuffer::layout` | method | `include/layers/LineBuffer.h:42` | `src/layers/LineBuffer.cpp:40` |
| `LineBuffer::viewport` | method | `include/layers/LineBuffer.h:43` | `src/layers/LineBuffer.cpp:66` |
| `LineBuffer::followsBottom` | method | `include/layers/LineBuffer.h:44` | `src/layers/LineBuffer.cpp:58` |
| `LineBuffer::markDirty` | method | `include/layers/LineBuffer.h:45` | `src/layers/LineBuffer.cpp:89` |
| `LineBuffer::blankRange` | method | `include/layers/LineBuffer.h:46` | `src/layers/LineBuffer.cpp:94` |
| `LineBuffer::appendEmptyLines` | method | `include/layers/LineBuffer.h:47` | `src/layers/LineBuffer.cpp:106` |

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
| `ParsedAnsi::ParsedAnsi` | constructor | `include/parsers/ParsedAnsi.h:10` | `src/parsers/ParsedAnsi.cpp:6` |
| `ParsedAnsi::mode` | method | `include/parsers/ParsedAnsi.h:12` | `src/parsers/ParsedAnsi.cpp:28` |
| `ParsedAnsi::isPrivate` | method | `include/parsers/ParsedAnsi.h:13` | `src/parsers/ParsedAnsi.cpp:32` |
| `ParsedAnsi::isSet` | method | `include/parsers/ParsedAnsi.h:14` | `src/parsers/ParsedAnsi.cpp:36` |
| `ParsedAnsi::args` | method | `include/parsers/ParsedAnsi.h:15` | `src/parsers/ParsedAnsi.cpp:40` |
| `ParsedAnsi::arg` | method | `include/parsers/ParsedAnsi.h:16` | `src/parsers/ParsedAnsi.cpp:44` |
| `ParsedAnsi::count` | method | `include/parsers/ParsedAnsi.h:17` | `src/parsers/ParsedAnsi.cpp:48` |
| `ParsedAnsi::position` | method | `include/parsers/ParsedAnsi.h:18` | `src/parsers/ParsedAnsi.cpp:52` |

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
| `PtyParser::parse(char b)` | method | `include/parsers/PtyParser.h:12` | `src/parsers/PtyParser.cpp:7` |
| `PtyParser::parse(const std::vector<char> &bytes)` | method | `include/parsers/PtyParser.h:12` | `src/parsers/PtyParser.cpp:7` |

## `include/layers/RenderGrid.h` / `src/layers/RenderGrid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `RenderGrid` | class | `include/layers/RenderGrid.h:16` | — |
| `RenderGrid::RenderGrid(int rows, int cols)` | constructor | `include/layers/RenderGrid.h:18` | `src/layers/RenderGrid.cpp:13` |
| `RenderGrid::RenderGrid` | copy constructor | `include/layers/RenderGrid.h:19` | deleted |
| `RenderGrid::operator=` | copy assignment | `include/layers/RenderGrid.h:20` | deleted |
| `RenderGrid::getHeight` | method | `include/layers/RenderGrid.h:22` | `src/layers/RenderGrid.cpp:18` |
| `RenderGrid::getWidth` | method | `include/layers/RenderGrid.h:23` | `src/layers/RenderGrid.cpp:22` |
| `RenderGrid::altScreenActive` | method | `include/layers/RenderGrid.h:26` | `src/layers/RenderGrid.cpp:38` |
| `RenderGrid::appCursorKeys` | method | `include/layers/RenderGrid.h:27` | `src/layers/RenderGrid.cpp:42` |
| `RenderGrid::getActiveScreen` | method | `include/layers/RenderGrid.h:24` | `src/layers/RenderGrid.cpp:26` |
| `RenderGrid::viewCursor` | method | `include/layers/RenderGrid.h:25` | `src/layers/RenderGrid.cpp:30` |
| `RenderGrid::formatRawData` | method | `include/layers/RenderGrid.h:29` | `src/layers/RenderGrid.cpp:46` |
| `RenderGrid::resize` | method | `include/layers/RenderGrid.h:30` | `src/layers/RenderGrid.cpp:53` |
| `RenderGrid::scrollView` | method | `include/layers/RenderGrid.h:31` | `src/layers/RenderGrid.cpp:61` |
| `RenderGrid::scrollViewToBottom` | method | `include/layers/RenderGrid.h:32` | `src/layers/RenderGrid.cpp:67` |
| `RenderGrid::applyToken` | method | `include/layers/RenderGrid.h:35` | `src/layers/RenderGrid.cpp:73` |
| `RenderGrid::applyAnsi` | method | `include/layers/RenderGrid.h:36` | `src/layers/RenderGrid.cpp:89` |
| `RenderGrid::setPrivateMode` | method | `include/layers/RenderGrid.h:37` | `src/layers/RenderGrid.cpp:114` |
| `RenderGrid::unsetPrivateMode` | method | `include/layers/RenderGrid.h:38` | `src/layers/RenderGrid.cpp:134` |
| `RenderGrid::enterAltScreen` | method | `include/layers/RenderGrid.h:39` | `src/layers/RenderGrid.cpp:155` |
| `RenderGrid::saveOrRestorePen` | method | `include/layers/RenderGrid.h:40` | `src/layers/RenderGrid.cpp:165` |
| `RenderGrid::savedPen` | method | `include/layers/RenderGrid.h:41` | `src/layers/RenderGrid.cpp:182` |
| `RenderGrid::applyPen` | method | `include/layers/RenderGrid.h:42` | `src/layers/RenderGrid.cpp:186` |
| `RenderGrid::selectGraphicRendition` | method | `include/layers/RenderGrid.h:43` | `src/layers/RenderGrid.cpp:191` |
| `RenderGrid::readExtendedColor` | method | `include/layers/RenderGrid.h:44` | `src/layers/RenderGrid.cpp:282` |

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
| `Screen::cellAt` | pure virtual | `include/layers/Screen.h:26` | overridden in `LineBuffer`, `Grid` |
| `Screen::cursor` | pure virtual | `include/layers/Screen.h:27` | overridden in `LineBuffer`, `Grid` |
| `Screen::resize` | pure virtual | `include/layers/Screen.h:28` | overridden in `LineBuffer`, `Grid` |
| `Screen::setPen` | method | `include/layers/Screen.h:30` | `src/layers/Screen.cpp:5` |
| `Screen::onPrintable` | method | `include/layers/Screen.h:32` | `src/layers/Screen.cpp:19` |
| `Screen::onBackspace` | method | `include/layers/Screen.h:33` | `src/layers/Screen.cpp:23` |
| `Screen::onTab` | method | `include/layers/Screen.h:34` | `src/layers/Screen.cpp:27` |
| `Screen::onCarriageReturn` | method | `include/layers/Screen.h:35` | `src/layers/Screen.cpp:33` |
| `Screen::onNewline` | method | `include/layers/Screen.h:36` | `src/layers/Screen.cpp:37` |
| `Screen::onEscape` | method | `include/layers/Screen.h:37` | `src/layers/Screen.cpp:41` |
| `Screen::cursorUp` | method | `include/layers/Screen.h:39` | `src/layers/Screen.cpp:67` |
| `Screen::cursorDown` | method | `include/layers/Screen.h:40` | `src/layers/Screen.cpp:73` |
| `Screen::cursorForward` | method | `include/layers/Screen.h:41` | `src/layers/Screen.cpp:79` |
| `Screen::cursorBackward` | method | `include/layers/Screen.h:42` | `src/layers/Screen.cpp:85` |
| `Screen::cursorToColumn` | method | `include/layers/Screen.h:43` | `src/layers/Screen.cpp:91` |
| `Screen::cursorToRow` | method | `include/layers/Screen.h:44` | `src/layers/Screen.cpp:97` |
| `Screen::cursorToPosition` | method | `include/layers/Screen.h:45` | `src/layers/Screen.cpp:103` |
| `Screen::eraseDisplay` | method | `include/layers/Screen.h:46` | `src/layers/Screen.cpp:107` |
| `Screen::eraseLine` | method | `include/layers/Screen.h:47` | `src/layers/Screen.cpp:111` |
| `Screen::deleteCharacters` | method | `include/layers/Screen.h:48` | `src/layers/Screen.cpp:115` |
| `Screen::getPen` | method | `include/layers/Screen.h:51` | `src/layers/Screen.cpp:9` |
| `Screen::blankCell` | method | `include/layers/Screen.h:52` | `src/layers/Screen.cpp:13` |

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
| `wxTerminal` | class | `include/gui/wxTerminal.h:18` | — |
| `wxTerminal::wxTerminal` | constructor | `include/gui/wxTerminal.h:20` | `src/gui/wxTerminal.cpp:18` |
| `wxTerminal::~wxTerminal` | destructor | `include/gui/wxTerminal.h:21` | `src/gui/wxTerminal.cpp:41` |
| `wxTerminal::OnReadWaiting` | override | `include/gui/wxTerminal.h:23` | `src/gui/wxTerminal.cpp:46` |
| `wxTerminal::OnWriteWaiting` | override | `include/gui/wxTerminal.h:24` | inline (empty) |
| `wxTerminal::OnExceptionWaiting` | override | `include/gui/wxTerminal.h:25` | `src/gui/wxTerminal.cpp:66` |
| `wxTerminal::render` | method | `include/gui/wxTerminal.h:27` | `src/gui/wxTerminal.cpp:79` |
| `wxTerminal::processKeyPress` | method | `include/gui/wxTerminal.h:28` | `src/gui/wxTerminal.cpp:148` |
| `wxTerminal::onResize` | method | `include/gui/wxTerminal.h:29` | `src/gui/wxTerminal.cpp:184` |
| `wxTerminal::onMouseWheel` | method | `include/gui/wxTerminal.h:30` | `src/gui/wxTerminal.cpp:189` |
| `wxTerminal::setColors` | method | `include/gui/wxTerminal.h:32` | `src/gui/wxTerminal.cpp:219` |
| `wxTerminal::setFont` | method | `include/gui/wxTerminal.h:33` | `src/gui/wxTerminal.cpp:226` |
| `wxTerminal::onShellExit` | method | `include/gui/wxTerminal.h:36` | `src/gui/wxTerminal.cpp:70` |
| `wxTerminal::fitGridToWindow` | method | `include/gui/wxTerminal.h:37` | `src/gui/wxTerminal.cpp:247` |
| `wxTerminal::colour` | method | `include/gui/wxTerminal.h:38` | `src/gui/wxTerminal.cpp:260` |
| `wxTerminal::fontFor` | method | `include/gui/wxTerminal.h:39` | `src/gui/wxTerminal.cpp:290` |
