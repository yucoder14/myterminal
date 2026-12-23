# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on.
Line numbers are a snapshot: update this file whenever code moves (see `CLAUDE.md`).

| Header | Source |
|---|---|
| `include/Cell.h` | header only |
| `include/Constants.h` | header only |
| `include/CsiHandlers.h` | header only |
| `include/EraseMode.h` | header only |
| `include/Grid.h` | `src/Grid.cpp` |
| `include/LineBuffer.h` | `src/LineBuffer.cpp` |
| `include/MyApp.h` | `src/MyApp.cpp` |
| `include/MyFrame.h` | `src/MyFrame.cpp` |
| `include/ParsedAnsi.h` | `src/ParsedAnsi.cpp` |
| `include/PrivateMode.h` | header only |
| `include/PtyData.h` | header only |
| `include/PtyParser.h` | `src/PtyParser.cpp` |
| `include/RenderGrid.h` | `src/RenderGrid.cpp` |
| `include/Screen.h` | `src/Screen.cpp` |
| `include/Setting.h` | header only |
| `include/Shell.h` | `src/Shell.cpp` |
| `include/TokenHandlers.h` | header only |
| `include/wxTerminal.h` | `src/wxTerminal.cpp` |

## `include/Cell.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Cell` | struct | `include/Cell.h:4` | — |

## `include/Constants.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ARROW_UP` | constant | `include/Constants.h:6` | in header |
| `ARROW_DOWN` | constant | `include/Constants.h:7` | in header |
| `ARROW_RIGHT` | constant | `include/Constants.h:8` | in header |
| `ARROW_LEFT` | constant | `include/Constants.h:9` | in header |
| `CONTROL_MASK` | constant | `include/Constants.h:11` | in header |

## `include/CsiHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `CsiHandler` | type alias | `include/CsiHandlers.h:9` | — |
| `CSI_HANDLERS` | constant | `include/CsiHandlers.h:11` | in header |

## `include/EraseMode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `EraseMode` | enum class | `include/EraseMode.h:4` | — |

## `include/Grid.h` / `src/Grid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Grid` | class | `include/Grid.h:10` | — |
| `Grid::Grid` | constructor | `include/Grid.h:12` | `src/Grid.cpp:5` |
| `Grid::putChar` | override | `include/Grid.h:14` | `src/Grid.cpp:22` |
| `Grid::lineFeed` | override | `include/Grid.h:15` | `src/Grid.cpp:37` |
| `Grid::carriageReturn` | override | `include/Grid.h:16` | `src/Grid.cpp:46` |
| `Grid::backspace` | override | `include/Grid.h:17` | `src/Grid.cpp:51` |
| `Grid::moveCursor` | override | `include/Grid.h:18` | `src/Grid.cpp:56` |
| `Grid::eraseInLine` | override | `include/Grid.h:19` | `src/Grid.cpp:62` |
| `Grid::eraseInDisplay` | override | `include/Grid.h:20` | `src/Grid.cpp:78` |
| `Grid::deleteChars` | override | `include/Grid.h:21` | `src/Grid.cpp:103` |
| `Grid::cellAt` | override | `include/Grid.h:23` | `src/Grid.cpp:110` |
| `Grid::cursor` | override | `include/Grid.h:24` | `src/Grid.cpp:118` |
| `Grid::resize` | override | `include/Grid.h:25` | `src/Grid.cpp:123` |
| `Grid::scrollUp` | method | `include/Grid.h:28` | `src/Grid.cpp:10` |
| `Grid::clearRow` | method | `include/Grid.h:29` | `src/Grid.cpp:15` |

## `include/LineBuffer.h` / `src/LineBuffer.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `LineBuffer` | class | `include/LineBuffer.h:12` | — |
| `LineBuffer::LineBuffer` | constructor | `include/LineBuffer.h:14` | `src/LineBuffer.cpp:5` |
| `LineBuffer::putChar` | override | `include/LineBuffer.h:16` | `src/LineBuffer.cpp:73` |
| `LineBuffer::lineFeed` | override | `include/LineBuffer.h:17` | `src/LineBuffer.cpp:87` |
| `LineBuffer::carriageReturn` | override | `include/LineBuffer.h:18` | `src/LineBuffer.cpp:104` |
| `LineBuffer::backspace` | override | `include/LineBuffer.h:19` | `src/LineBuffer.cpp:110` |
| `LineBuffer::moveCursor` | override | `include/LineBuffer.h:20` | `src/LineBuffer.cpp:119` |
| `LineBuffer::eraseInLine` | override | `include/LineBuffer.h:21` | `src/LineBuffer.cpp:139` |
| `LineBuffer::eraseInDisplay` | override | `include/LineBuffer.h:22` | `src/LineBuffer.cpp:174` |
| `LineBuffer::deleteChars` | override | `include/LineBuffer.h:23` | `src/LineBuffer.cpp:227` |
| `LineBuffer::cellAt` | override | `include/LineBuffer.h:25` | `src/LineBuffer.cpp:246` |
| `LineBuffer::cursor` | override | `include/LineBuffer.h:26` | `src/LineBuffer.cpp:269` |
| `LineBuffer::resize` | override | `include/LineBuffer.h:27` | `src/LineBuffer.cpp:283` |
| `LineBuffer::Row` | type alias | `include/LineBuffer.h:30` | — |
| `LineBuffer::pendingWrapActive` | method | `include/LineBuffer.h:32` | `src/LineBuffer.cpp:9` |
| `LineBuffer::cursorSegment` | method | `include/LineBuffer.h:33` | `src/LineBuffer.cpp:13` |
| `LineBuffer::cursorColumn` | method | `include/LineBuffer.h:34` | `src/LineBuffer.cpp:20` |
| `LineBuffer::contentRows` | method | `include/LineBuffer.h:35` | `src/LineBuffer.cpp:27` |
| `LineBuffer::lineRows` | method | `include/LineBuffer.h:36` | `src/LineBuffer.cpp:32` |
| `LineBuffer::layout` | method | `include/LineBuffer.h:37` | `src/LineBuffer.cpp:40` |
| `LineBuffer::blankRange` | method | `include/LineBuffer.h:38` | `src/LineBuffer.cpp:58` |
| `LineBuffer::appendEmptyLines` | method | `include/LineBuffer.h:39` | `src/LineBuffer.cpp:66` |

## `include/MyApp.h` / `src/MyApp.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MyApp` | class | `include/MyApp.h:6` | — |
| `MyApp::OnInit` | method | `include/MyApp.h:8` | `src/MyApp.cpp:6` |
| `DECLARE_APP(MyApp)` | wx macro | `include/MyApp.h:11` | — |
| `IMPLEMENT_APP(MyApp)` | wx macro | — | `src/MyApp.cpp:4` |

## `include/MyFrame.h` / `src/MyFrame.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MyFrame` | class | `include/MyFrame.h:8` | — |
| `MyFrame::MyFrame` | constructor | `include/MyFrame.h:10` | `src/MyFrame.cpp:3` |

## `include/ParsedAnsi.h` / `src/ParsedAnsi.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ParsedAnsi` | class | `include/ParsedAnsi.h:8` | — |
| `ParsedAnsi::ParsedAnsi` | constructor | `include/ParsedAnsi.h:10` | `src/ParsedAnsi.cpp:6` |
| `ParsedAnsi::mode` | method | `include/ParsedAnsi.h:12` | `src/ParsedAnsi.cpp:28` |
| `ParsedAnsi::isPrivate` | method | `include/ParsedAnsi.h:13` | `src/ParsedAnsi.cpp:32` |
| `ParsedAnsi::isSet` | method | `include/ParsedAnsi.h:14` | `src/ParsedAnsi.cpp:36` |
| `ParsedAnsi::args` | method | `include/ParsedAnsi.h:15` | `src/ParsedAnsi.cpp:40` |
| `ParsedAnsi::arg` | method | `include/ParsedAnsi.h:16` | `src/ParsedAnsi.cpp:44` |
| `ParsedAnsi::count` | method | `include/ParsedAnsi.h:17` | `src/ParsedAnsi.cpp:48` |
| `ParsedAnsi::position` | method | `include/ParsedAnsi.h:18` | `src/ParsedAnsi.cpp:52` |

## `include/PrivateMode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `PrivateMode` | enum class | `include/PrivateMode.h:4` | — |

## `include/PtyData.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `ControlChar` | enum class | `include/PtyData.h:6` | — |
| `PtyDataType` | enum class | `include/PtyData.h:15` | — |
| `PtyData` | struct | `include/PtyData.h:26` | — |

## `include/PtyParser.h` / `src/PtyParser.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `PtyParser` | class | `include/PtyParser.h:10` | — |
| `PtyParser::parse(char b)` | method | `include/PtyParser.h:12` | `src/PtyParser.cpp:5` |
| `PtyParser::parse(const std::vector<char> &bytes)` | method | `include/PtyParser.h:13` | `src/PtyParser.cpp:58` |

## `include/RenderGrid.h` / `src/RenderGrid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `RenderGrid` | class | `include/RenderGrid.h:12` | — |
| `RenderGrid::RenderGrid(int rows, int cols)` | constructor | `include/RenderGrid.h:14` | `src/RenderGrid.cpp:9` |
| `RenderGrid::RenderGrid` | copy constructor | `include/RenderGrid.h:15` | deleted |
| `RenderGrid::operator=` | copy assignment | `include/RenderGrid.h:16` | deleted |
| `RenderGrid::getHeight` | method | `include/RenderGrid.h:18` | `src/RenderGrid.cpp:14` |
| `RenderGrid::getWidth` | method | `include/RenderGrid.h:19` | `src/RenderGrid.cpp:18` |
| `RenderGrid::getActiveScreen` | method | `include/RenderGrid.h:20` | `src/RenderGrid.cpp:22` |
| `RenderGrid::formatRawData` | method | `include/RenderGrid.h:22` | `src/RenderGrid.cpp:26` |
| `RenderGrid::resize` | method | `include/RenderGrid.h:23` | `src/RenderGrid.cpp:33` |
| `RenderGrid::applyToken` | method | `include/RenderGrid.h:26` | `src/RenderGrid.cpp:41` |
| `RenderGrid::applyAnsi` | method | `include/RenderGrid.h:27` | `src/RenderGrid.cpp:53` |
| `RenderGrid::setPrivateMode` | method | `include/RenderGrid.h:28` | `src/RenderGrid.cpp:73` |
| `RenderGrid::unsetPrivateMode` | method | `include/RenderGrid.h:29` | `src/RenderGrid.cpp:89` |

## `include/Screen.h` / `src/Screen.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Screen` | class | `include/Screen.h:11` | — |
| `Screen::~Screen` | destructor | `include/Screen.h:13` | defaulted |
| `Screen::putChar` | pure virtual | `include/Screen.h:15` | overridden in `LineBuffer`, `Grid` |
| `Screen::lineFeed` | pure virtual | `include/Screen.h:16` | overridden in `LineBuffer`, `Grid` |
| `Screen::carriageReturn` | pure virtual | `include/Screen.h:17` | overridden in `LineBuffer`, `Grid` |
| `Screen::backspace` | pure virtual | `include/Screen.h:18` | overridden in `LineBuffer`, `Grid` |
| `Screen::moveCursor` | pure virtual | `include/Screen.h:19` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInLine` | pure virtual | `include/Screen.h:20` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInDisplay` | pure virtual | `include/Screen.h:21` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteChars` | pure virtual | `include/Screen.h:22` | overridden in `LineBuffer`, `Grid` |
| `Screen::cellAt` | pure virtual | `include/Screen.h:24` | overridden in `LineBuffer`, `Grid` |
| `Screen::cursor` | pure virtual | `include/Screen.h:25` | overridden in `LineBuffer`, `Grid` |
| `Screen::resize` | pure virtual | `include/Screen.h:26` | overridden in `LineBuffer`, `Grid` |
| `Screen::onPrintable` | method | `include/Screen.h:28` | `src/Screen.cpp:3` |
| `Screen::onBackspace` | method | `include/Screen.h:29` | `src/Screen.cpp:7` |
| `Screen::onTab` | method | `include/Screen.h:30` | `src/Screen.cpp:11` |
| `Screen::onCarriageReturn` | method | `include/Screen.h:31` | `src/Screen.cpp:17` |
| `Screen::onNewline` | method | `include/Screen.h:32` | `src/Screen.cpp:21` |
| `Screen::cursorUp` | method | `include/Screen.h:34` | `src/Screen.cpp:25` |
| `Screen::cursorDown` | method | `include/Screen.h:35` | `src/Screen.cpp:31` |
| `Screen::cursorForward` | method | `include/Screen.h:36` | `src/Screen.cpp:37` |
| `Screen::cursorBackward` | method | `include/Screen.h:37` | `src/Screen.cpp:43` |
| `Screen::cursorToColumn` | method | `include/Screen.h:38` | `src/Screen.cpp:49` |
| `Screen::cursorToRow` | method | `include/Screen.h:39` | `src/Screen.cpp:55` |
| `Screen::cursorToPosition` | method | `include/Screen.h:40` | `src/Screen.cpp:61` |
| `Screen::eraseDisplay` | method | `include/Screen.h:41` | `src/Screen.cpp:65` |
| `Screen::eraseLine` | method | `include/Screen.h:42` | `src/Screen.cpp:69` |
| `Screen::deleteCharacters` | method | `include/Screen.h:43` | `src/Screen.cpp:73` |

## `include/Setting.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Setting` | struct | `include/Setting.h:6` | — |
| `Setting::Background` | nested struct | `include/Setting.h:7` | — |
| `Setting::Fonts` | nested struct | `include/Setting.h:13` | — |

## `include/Shell.h` / `src/Shell.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Shell` | class | `include/Shell.h:9` | — |
| `Shell::Shell()` | constructor | `include/Shell.h:11` | defaulted |
| `Shell::~Shell` | destructor | `include/Shell.h:12` | `src/Shell.cpp:13` |
| `Shell::Shell` | copy constructor | `include/Shell.h:13` | deleted |
| `Shell::operator=` | copy assignment | `include/Shell.h:14` | deleted |
| `Shell::spawn` | method | `include/Shell.h:16` | `src/Shell.cpp:17` |
| `Shell::read` | method | `include/Shell.h:17` | `src/Shell.cpp:41` |
| `Shell::write` | method | `include/Shell.h:18` | `src/Shell.cpp:71` |
| `Shell::setWindowSize` | method | `include/Shell.h:19` | `src/Shell.cpp:77` |
| `Shell::close` | method | `include/Shell.h:20` | `src/Shell.cpp:88` |
| `Shell::fd` | method | `include/Shell.h:21` | `src/Shell.cpp:101` |
| `Shell::exited` | method | `include/Shell.h:22` | `src/Shell.cpp:105` |
| `Shell::MIN_READ_SIZE` | constant | `include/Shell.h:24` | in header |

## `include/TokenHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `TokenHandler` | type alias | `include/TokenHandlers.h:9` | — |
| `TOKEN_HANDLERS` | constant | `include/TokenHandlers.h:11` | in header |

## `include/wxTerminal.h` / `src/wxTerminal.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `wxTerminal` | class | `include/wxTerminal.h:16` | — |
| `wxTerminal::wxTerminal` | constructor | `include/wxTerminal.h:18` | `src/wxTerminal.cpp:13` |
| `wxTerminal::~wxTerminal` | destructor | `include/wxTerminal.h:19` | `src/wxTerminal.cpp:35` |
| `wxTerminal::OnReadWaiting` | override | `include/wxTerminal.h:21` | `src/wxTerminal.cpp:40` |
| `wxTerminal::OnWriteWaiting` | override | `include/wxTerminal.h:22` | inline (empty) |
| `wxTerminal::OnExceptionWaiting` | override | `include/wxTerminal.h:23` | `src/wxTerminal.cpp:60` |
| `wxTerminal::render` | method | `include/wxTerminal.h:25` | `src/wxTerminal.cpp:73` |
| `wxTerminal::processKeyPress` | method | `include/wxTerminal.h:26` | `src/wxTerminal.cpp:102` |
| `wxTerminal::onResize` | method | `include/wxTerminal.h:27` | `src/wxTerminal.cpp:132` |
| `wxTerminal::setBackground` | method | `include/wxTerminal.h:29` | `src/wxTerminal.cpp:137` |
| `wxTerminal::setFont` | method | `include/wxTerminal.h:30` | `src/wxTerminal.cpp:146` |
| `wxTerminal::onShellExit` | method | `include/wxTerminal.h:33` | `src/wxTerminal.cpp:64` |
| `wxTerminal::fitGridToWindow` | method | `include/wxTerminal.h:34` | `src/wxTerminal.cpp:163` |
