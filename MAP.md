# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on.
Line numbers are a snapshot: update this file whenever code moves (see `CLAUDE.md`).

| Header | Source |
|---|---|
| `include/values/Cell.h` | header only |
| `include/values/Constants.h` | header only |
| `include/layers/CsiHandlers.h` | header only |
| `include/values/EraseMode.h` | header only |
| `include/values/EscapeCommand.h` | header only |
| `include/layers/Grid.h` | `src/layers/Grid.cpp` |
| `include/layers/LineBuffer.h` | `src/layers/LineBuffer.cpp` |
| `include/gui/MyApp.h` | `src/gui/MyApp.cpp` |
| `include/gui/MyFrame.h` | `src/gui/MyFrame.cpp` |
| `include/parsers/ParsedAnsi.h` | `src/parsers/ParsedAnsi.cpp` |
| `include/values/PrivateMode.h` | header only |
| `include/values/PtyData.h` | header only |
| `include/parsers/PtyParser.h` | `src/parsers/PtyParser.cpp` |
| `include/layers/RenderGrid.h` | `src/layers/RenderGrid.cpp` |
| `include/layers/Screen.h` | `src/layers/Screen.cpp` |
| `include/values/Setting.h` | header only |
| `include/core/Shell.h` | `src/core/Shell.cpp` |
| `include/layers/TokenHandlers.h` | header only |
| `include/gui/wxTerminal.h` | `src/gui/wxTerminal.cpp` |

## `include/values/Cell.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Cell` | struct | `include/values/Cell.h:4` | — |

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
| `LineBuffer::putChar` | override | `include/layers/LineBuffer.h:16` | `src/layers/LineBuffer.cpp:109` |
| `LineBuffer::lineFeed` | override | `include/layers/LineBuffer.h:17` | `src/layers/LineBuffer.cpp:123` |
| `LineBuffer::reverseIndex` | override | `include/layers/LineBuffer.h:18` | `src/layers/LineBuffer.cpp:140` |
| `LineBuffer::carriageReturn` | override | `include/layers/LineBuffer.h:19` | `src/layers/LineBuffer.cpp:151` |
| `LineBuffer::backspace` | override | `include/layers/LineBuffer.h:20` | `src/layers/LineBuffer.cpp:157` |
| `LineBuffer::moveCursor` | override | `include/layers/LineBuffer.h:21` | `src/layers/LineBuffer.cpp:166` |
| `LineBuffer::eraseInLine` | override | `include/layers/LineBuffer.h:22` | `src/layers/LineBuffer.cpp:186` |
| `LineBuffer::eraseInDisplay` | override | `include/layers/LineBuffer.h:23` | `src/layers/LineBuffer.cpp:221` |
| `LineBuffer::deleteChars` | override | `include/layers/LineBuffer.h:24` | `src/layers/LineBuffer.cpp:275` |
| `LineBuffer::cellAt` | override | `include/layers/LineBuffer.h:26` | `src/layers/LineBuffer.cpp:294` |
| `LineBuffer::cursor` | override | `include/layers/LineBuffer.h:27` | `src/layers/LineBuffer.cpp:317` |
| `LineBuffer::resize` | override | `include/layers/LineBuffer.h:28` | `src/layers/LineBuffer.cpp:345` |
| `LineBuffer::viewCursor` | method | `include/layers/LineBuffer.h:30` | `src/layers/LineBuffer.cpp:331` |
| `LineBuffer::scrollView` | method | `include/layers/LineBuffer.h:31` | `src/layers/LineBuffer.cpp:358` |
| `LineBuffer::scrollViewToBottom` | method | `include/layers/LineBuffer.h:32` | `src/layers/LineBuffer.cpp:393` |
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
| `LineBuffer::appendEmptyLines` | method | `include/layers/LineBuffer.h:47` | `src/layers/LineBuffer.cpp:102` |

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
| `PtyParser::parse(const std::vector<char> &bytes)` | method | `include/parsers/PtyParser.h:13` | `src/parsers/PtyParser.cpp:65` |

## `include/layers/RenderGrid.h` / `src/layers/RenderGrid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `RenderGrid` | class | `include/layers/RenderGrid.h:12` | — |
| `RenderGrid::RenderGrid(int rows, int cols)` | constructor | `include/layers/RenderGrid.h:14` | `src/layers/RenderGrid.cpp:9` |
| `RenderGrid::RenderGrid` | copy constructor | `include/layers/RenderGrid.h:15` | deleted |
| `RenderGrid::operator=` | copy assignment | `include/layers/RenderGrid.h:16` | deleted |
| `RenderGrid::getHeight` | method | `include/layers/RenderGrid.h:18` | `src/layers/RenderGrid.cpp:14` |
| `RenderGrid::getWidth` | method | `include/layers/RenderGrid.h:19` | `src/layers/RenderGrid.cpp:18` |
| `RenderGrid::altScreenActive` | method | `include/layers/RenderGrid.h:22` | `src/layers/RenderGrid.cpp:34` |
| `RenderGrid::appCursorKeys` | method | `include/layers/RenderGrid.h:23` | `src/layers/RenderGrid.cpp:38` |
| `RenderGrid::getActiveScreen` | method | `include/layers/RenderGrid.h:20` | `src/layers/RenderGrid.cpp:22` |
| `RenderGrid::viewCursor` | method | `include/layers/RenderGrid.h:21` | `src/layers/RenderGrid.cpp:26` |
| `RenderGrid::formatRawData` | method | `include/layers/RenderGrid.h:25` | `src/layers/RenderGrid.cpp:42` |
| `RenderGrid::resize` | method | `include/layers/RenderGrid.h:26` | `src/layers/RenderGrid.cpp:49` |
| `RenderGrid::scrollView` | method | `include/layers/RenderGrid.h:27` | `src/layers/RenderGrid.cpp:57` |
| `RenderGrid::scrollViewToBottom` | method | `include/layers/RenderGrid.h:28` | `src/layers/RenderGrid.cpp:63` |
| `RenderGrid::applyToken` | method | `include/layers/RenderGrid.h:31` | `src/layers/RenderGrid.cpp:69` |
| `RenderGrid::applyAnsi` | method | `include/layers/RenderGrid.h:32` | `src/layers/RenderGrid.cpp:81` |
| `RenderGrid::setPrivateMode` | method | `include/layers/RenderGrid.h:33` | `src/layers/RenderGrid.cpp:101` |
| `RenderGrid::unsetPrivateMode` | method | `include/layers/RenderGrid.h:34` | `src/layers/RenderGrid.cpp:121` |

## `include/layers/Screen.h` / `src/layers/Screen.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Screen` | class | `include/layers/Screen.h:11` | — |
| `Screen::~Screen` | destructor | `include/layers/Screen.h:13` | defaulted |
| `Screen::putChar` | pure virtual | `include/layers/Screen.h:15` | overridden in `LineBuffer`, `Grid` |
| `Screen::lineFeed` | pure virtual | `include/layers/Screen.h:16` | overridden in `LineBuffer`, `Grid` |
| `Screen::reverseIndex` | pure virtual | `include/layers/Screen.h:17` | overridden in `LineBuffer`, `Grid` |
| `Screen::carriageReturn` | pure virtual | `include/layers/Screen.h:18` | overridden in `LineBuffer`, `Grid` |
| `Screen::backspace` | pure virtual | `include/layers/Screen.h:19` | overridden in `LineBuffer`, `Grid` |
| `Screen::moveCursor` | pure virtual | `include/layers/Screen.h:20` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInLine` | pure virtual | `include/layers/Screen.h:21` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInDisplay` | pure virtual | `include/layers/Screen.h:22` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteChars` | pure virtual | `include/layers/Screen.h:23` | overridden in `LineBuffer`, `Grid` |
| `Screen::cellAt` | pure virtual | `include/layers/Screen.h:25` | overridden in `LineBuffer`, `Grid` |
| `Screen::cursor` | pure virtual | `include/layers/Screen.h:26` | overridden in `LineBuffer`, `Grid` |
| `Screen::resize` | pure virtual | `include/layers/Screen.h:27` | overridden in `LineBuffer`, `Grid` |
| `Screen::onPrintable` | method | `include/layers/Screen.h:29` | `src/layers/Screen.cpp:5` |
| `Screen::onBackspace` | method | `include/layers/Screen.h:30` | `src/layers/Screen.cpp:9` |
| `Screen::onTab` | method | `include/layers/Screen.h:31` | `src/layers/Screen.cpp:13` |
| `Screen::onCarriageReturn` | method | `include/layers/Screen.h:32` | `src/layers/Screen.cpp:19` |
| `Screen::onNewline` | method | `include/layers/Screen.h:33` | `src/layers/Screen.cpp:23` |
| `Screen::onEscape` | method | `include/layers/Screen.h:34` | `src/layers/Screen.cpp:27` |
| `Screen::cursorUp` | method | `include/layers/Screen.h:36` | `src/layers/Screen.cpp:53` |
| `Screen::cursorDown` | method | `include/layers/Screen.h:37` | `src/layers/Screen.cpp:59` |
| `Screen::cursorForward` | method | `include/layers/Screen.h:38` | `src/layers/Screen.cpp:65` |
| `Screen::cursorBackward` | method | `include/layers/Screen.h:39` | `src/layers/Screen.cpp:71` |
| `Screen::cursorToColumn` | method | `include/layers/Screen.h:40` | `src/layers/Screen.cpp:77` |
| `Screen::cursorToRow` | method | `include/layers/Screen.h:41` | `src/layers/Screen.cpp:83` |
| `Screen::cursorToPosition` | method | `include/layers/Screen.h:42` | `src/layers/Screen.cpp:89` |
| `Screen::eraseDisplay` | method | `include/layers/Screen.h:43` | `src/layers/Screen.cpp:93` |
| `Screen::eraseLine` | method | `include/layers/Screen.h:44` | `src/layers/Screen.cpp:97` |
| `Screen::deleteCharacters` | method | `include/layers/Screen.h:45` | `src/layers/Screen.cpp:101` |

## `include/values/Setting.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Setting` | struct | `include/values/Setting.h:6` | — |
| `Setting::Background` | nested struct | `include/values/Setting.h:7` | — |
| `Setting::Fonts` | nested struct | `include/values/Setting.h:13` | — |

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

## `include/layers/TokenHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `TokenHandler` | type alias | `include/layers/TokenHandlers.h:9` | — |
| `TOKEN_HANDLERS` | constant | `include/layers/TokenHandlers.h:11` | in header |

## `include/gui/wxTerminal.h` / `src/gui/wxTerminal.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `wxTerminal` | class | `include/gui/wxTerminal.h:16` | — |
| `wxTerminal::wxTerminal` | constructor | `include/gui/wxTerminal.h:18` | `src/gui/wxTerminal.cpp:15` |
| `wxTerminal::~wxTerminal` | destructor | `include/gui/wxTerminal.h:19` | `src/gui/wxTerminal.cpp:38` |
| `wxTerminal::OnReadWaiting` | override | `include/gui/wxTerminal.h:21` | `src/gui/wxTerminal.cpp:43` |
| `wxTerminal::OnWriteWaiting` | override | `include/gui/wxTerminal.h:22` | inline (empty) |
| `wxTerminal::OnExceptionWaiting` | override | `include/gui/wxTerminal.h:23` | `src/gui/wxTerminal.cpp:63` |
| `wxTerminal::render` | method | `include/gui/wxTerminal.h:25` | `src/gui/wxTerminal.cpp:76` |
| `wxTerminal::processKeyPress` | method | `include/gui/wxTerminal.h:26` | `src/gui/wxTerminal.cpp:107` |
| `wxTerminal::onResize` | method | `include/gui/wxTerminal.h:27` | `src/gui/wxTerminal.cpp:143` |
| `wxTerminal::onMouseWheel` | method | `include/gui/wxTerminal.h:28` | `src/gui/wxTerminal.cpp:148` |
| `wxTerminal::setBackground` | method | `include/gui/wxTerminal.h:30` | `src/gui/wxTerminal.cpp:178` |
| `wxTerminal::setFont` | method | `include/gui/wxTerminal.h:31` | `src/gui/wxTerminal.cpp:187` |
| `wxTerminal::onShellExit` | method | `include/gui/wxTerminal.h:34` | `src/gui/wxTerminal.cpp:67` |
| `wxTerminal::fitGridToWindow` | method | `include/gui/wxTerminal.h:35` | `src/gui/wxTerminal.cpp:204` |
