# Code map

Where every class, function, enum and constant is declared and defined, with the line it starts on.
Line numbers are a snapshot: update this file whenever code moves (see `CLAUDE.md`).

| Header | Source |
|---|---|
| `include/values/Cell.h` | header only |
| `include/values/Constants.h` | header only |
| `include/layers/CsiHandlers.h` | header only |
| `include/values/EraseMode.h` | header only |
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
| `CONTROL_MASK` | constant | `include/values/Constants.h:11` | in header |

## `include/layers/CsiHandlers.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `CsiHandler` | type alias | `include/layers/CsiHandlers.h:9` | — |
| `CSI_HANDLERS` | constant | `include/layers/CsiHandlers.h:11` | in header |

## `include/values/EraseMode.h` (header only)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `EraseMode` | enum class | `include/values/EraseMode.h:4` | — |

## `include/layers/Grid.h` / `src/layers/Grid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Grid` | class | `include/layers/Grid.h:10` | — |
| `Grid::Grid` | constructor | `include/layers/Grid.h:12` | `src/layers/Grid.cpp:5` |
| `Grid::putChar` | override | `include/layers/Grid.h:14` | `src/layers/Grid.cpp:22` |
| `Grid::lineFeed` | override | `include/layers/Grid.h:15` | `src/layers/Grid.cpp:37` |
| `Grid::carriageReturn` | override | `include/layers/Grid.h:16` | `src/layers/Grid.cpp:46` |
| `Grid::backspace` | override | `include/layers/Grid.h:17` | `src/layers/Grid.cpp:51` |
| `Grid::moveCursor` | override | `include/layers/Grid.h:18` | `src/layers/Grid.cpp:56` |
| `Grid::eraseInLine` | override | `include/layers/Grid.h:19` | `src/layers/Grid.cpp:62` |
| `Grid::eraseInDisplay` | override | `include/layers/Grid.h:20` | `src/layers/Grid.cpp:78` |
| `Grid::deleteChars` | override | `include/layers/Grid.h:21` | `src/layers/Grid.cpp:103` |
| `Grid::cellAt` | override | `include/layers/Grid.h:23` | `src/layers/Grid.cpp:110` |
| `Grid::cursor` | override | `include/layers/Grid.h:24` | `src/layers/Grid.cpp:118` |
| `Grid::resize` | override | `include/layers/Grid.h:25` | `src/layers/Grid.cpp:123` |
| `Grid::scrollUp` | method | `include/layers/Grid.h:28` | `src/layers/Grid.cpp:10` |
| `Grid::clearRow` | method | `include/layers/Grid.h:29` | `src/layers/Grid.cpp:15` |

## `include/layers/LineBuffer.h` / `src/layers/LineBuffer.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `LineBuffer` | class | `include/layers/LineBuffer.h:12` | — |
| `LineBuffer::LineBuffer` | constructor | `include/layers/LineBuffer.h:14` | `src/layers/LineBuffer.cpp:5` |
| `LineBuffer::putChar` | override | `include/layers/LineBuffer.h:16` | `src/layers/LineBuffer.cpp:109` |
| `LineBuffer::lineFeed` | override | `include/layers/LineBuffer.h:17` | `src/layers/LineBuffer.cpp:123` |
| `LineBuffer::carriageReturn` | override | `include/layers/LineBuffer.h:18` | `src/layers/LineBuffer.cpp:140` |
| `LineBuffer::backspace` | override | `include/layers/LineBuffer.h:19` | `src/layers/LineBuffer.cpp:146` |
| `LineBuffer::moveCursor` | override | `include/layers/LineBuffer.h:20` | `src/layers/LineBuffer.cpp:155` |
| `LineBuffer::eraseInLine` | override | `include/layers/LineBuffer.h:21` | `src/layers/LineBuffer.cpp:175` |
| `LineBuffer::eraseInDisplay` | override | `include/layers/LineBuffer.h:22` | `src/layers/LineBuffer.cpp:210` |
| `LineBuffer::deleteChars` | override | `include/layers/LineBuffer.h:23` | `src/layers/LineBuffer.cpp:264` |
| `LineBuffer::cellAt` | override | `include/layers/LineBuffer.h:25` | `src/layers/LineBuffer.cpp:283` |
| `LineBuffer::cursor` | override | `include/layers/LineBuffer.h:26` | `src/layers/LineBuffer.cpp:306` |
| `LineBuffer::resize` | override | `include/layers/LineBuffer.h:27` | `src/layers/LineBuffer.cpp:334` |
| `LineBuffer::scrollView` | method | `include/layers/LineBuffer.h:29` | `src/layers/LineBuffer.cpp:347` |
| `LineBuffer::scrollViewToBottom` | method | `include/layers/LineBuffer.h:30` | `src/layers/LineBuffer.cpp:382` |
| `LineBuffer::Row` | type alias | `include/layers/LineBuffer.h:33` | — |
| `LineBuffer::pendingWrapActive` | method | `include/layers/LineBuffer.h:35` | `src/layers/LineBuffer.cpp:9` |
| `LineBuffer::cursorSegment` | method | `include/layers/LineBuffer.h:36` | `src/layers/LineBuffer.cpp:13` |
| `LineBuffer::cursorColumn` | method | `include/layers/LineBuffer.h:37` | `src/layers/LineBuffer.cpp:20` |
| `LineBuffer::contentRows` | method | `include/layers/LineBuffer.h:38` | `src/layers/LineBuffer.cpp:27` |
| `LineBuffer::lineRows` | method | `include/layers/LineBuffer.h:39` | `src/layers/LineBuffer.cpp:32` |
| `LineBuffer::layout` | method | `include/layers/LineBuffer.h:40` | `src/layers/LineBuffer.cpp:40` |
| `LineBuffer::viewport` | method | `include/layers/LineBuffer.h:41` | `src/layers/LineBuffer.cpp:66` |
| `LineBuffer::followsBottom` | method | `include/layers/LineBuffer.h:42` | `src/layers/LineBuffer.cpp:58` |
| `LineBuffer::screenCursor` | method | `include/layers/LineBuffer.h:43` | `src/layers/LineBuffer.cpp:320` |
| `LineBuffer::markDirty` | method | `include/layers/LineBuffer.h:44` | `src/layers/LineBuffer.cpp:89` |
| `LineBuffer::blankRange` | method | `include/layers/LineBuffer.h:45` | `src/layers/LineBuffer.cpp:94` |
| `LineBuffer::appendEmptyLines` | method | `include/layers/LineBuffer.h:46` | `src/layers/LineBuffer.cpp:102` |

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
| `PtyParser::parse(char b)` | method | `include/parsers/PtyParser.h:12` | `src/parsers/PtyParser.cpp:5` |
| `PtyParser::parse(const std::vector<char> &bytes)` | method | `include/parsers/PtyParser.h:13` | `src/parsers/PtyParser.cpp:58` |

## `include/layers/RenderGrid.h` / `src/layers/RenderGrid.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `RenderGrid` | class | `include/layers/RenderGrid.h:12` | — |
| `RenderGrid::RenderGrid(int rows, int cols)` | constructor | `include/layers/RenderGrid.h:14` | `src/layers/RenderGrid.cpp:9` |
| `RenderGrid::RenderGrid` | copy constructor | `include/layers/RenderGrid.h:15` | deleted |
| `RenderGrid::operator=` | copy assignment | `include/layers/RenderGrid.h:16` | deleted |
| `RenderGrid::getHeight` | method | `include/layers/RenderGrid.h:18` | `src/layers/RenderGrid.cpp:14` |
| `RenderGrid::getWidth` | method | `include/layers/RenderGrid.h:19` | `src/layers/RenderGrid.cpp:18` |
| `RenderGrid::getActiveScreen` | method | `include/layers/RenderGrid.h:20` | `src/layers/RenderGrid.cpp:22` |
| `RenderGrid::formatRawData` | method | `include/layers/RenderGrid.h:22` | `src/layers/RenderGrid.cpp:26` |
| `RenderGrid::resize` | method | `include/layers/RenderGrid.h:23` | `src/layers/RenderGrid.cpp:33` |
| `RenderGrid::scrollView` | method | `include/layers/RenderGrid.h:24` | `src/layers/RenderGrid.cpp:41` |
| `RenderGrid::scrollViewToBottom` | method | `include/layers/RenderGrid.h:25` | `src/layers/RenderGrid.cpp:47` |
| `RenderGrid::applyToken` | method | `include/layers/RenderGrid.h:28` | `src/layers/RenderGrid.cpp:53` |
| `RenderGrid::applyAnsi` | method | `include/layers/RenderGrid.h:29` | `src/layers/RenderGrid.cpp:65` |
| `RenderGrid::setPrivateMode` | method | `include/layers/RenderGrid.h:30` | `src/layers/RenderGrid.cpp:85` |
| `RenderGrid::unsetPrivateMode` | method | `include/layers/RenderGrid.h:31` | `src/layers/RenderGrid.cpp:102` |

## `include/layers/Screen.h` / `src/layers/Screen.cpp`

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Screen` | class | `include/layers/Screen.h:11` | — |
| `Screen::~Screen` | destructor | `include/layers/Screen.h:13` | defaulted |
| `Screen::putChar` | pure virtual | `include/layers/Screen.h:15` | overridden in `LineBuffer`, `Grid` |
| `Screen::lineFeed` | pure virtual | `include/layers/Screen.h:16` | overridden in `LineBuffer`, `Grid` |
| `Screen::carriageReturn` | pure virtual | `include/layers/Screen.h:17` | overridden in `LineBuffer`, `Grid` |
| `Screen::backspace` | pure virtual | `include/layers/Screen.h:18` | overridden in `LineBuffer`, `Grid` |
| `Screen::moveCursor` | pure virtual | `include/layers/Screen.h:19` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInLine` | pure virtual | `include/layers/Screen.h:20` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInDisplay` | pure virtual | `include/layers/Screen.h:21` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteChars` | pure virtual | `include/layers/Screen.h:22` | overridden in `LineBuffer`, `Grid` |
| `Screen::cellAt` | pure virtual | `include/layers/Screen.h:24` | overridden in `LineBuffer`, `Grid` |
| `Screen::cursor` | pure virtual | `include/layers/Screen.h:25` | overridden in `LineBuffer`, `Grid` |
| `Screen::resize` | pure virtual | `include/layers/Screen.h:26` | overridden in `LineBuffer`, `Grid` |
| `Screen::onPrintable` | method | `include/layers/Screen.h:28` | `src/layers/Screen.cpp:3` |
| `Screen::onBackspace` | method | `include/layers/Screen.h:29` | `src/layers/Screen.cpp:7` |
| `Screen::onTab` | method | `include/layers/Screen.h:30` | `src/layers/Screen.cpp:11` |
| `Screen::onCarriageReturn` | method | `include/layers/Screen.h:31` | `src/layers/Screen.cpp:17` |
| `Screen::onNewline` | method | `include/layers/Screen.h:32` | `src/layers/Screen.cpp:21` |
| `Screen::cursorUp` | method | `include/layers/Screen.h:34` | `src/layers/Screen.cpp:25` |
| `Screen::cursorDown` | method | `include/layers/Screen.h:35` | `src/layers/Screen.cpp:31` |
| `Screen::cursorForward` | method | `include/layers/Screen.h:36` | `src/layers/Screen.cpp:37` |
| `Screen::cursorBackward` | method | `include/layers/Screen.h:37` | `src/layers/Screen.cpp:43` |
| `Screen::cursorToColumn` | method | `include/layers/Screen.h:38` | `src/layers/Screen.cpp:49` |
| `Screen::cursorToRow` | method | `include/layers/Screen.h:39` | `src/layers/Screen.cpp:55` |
| `Screen::cursorToPosition` | method | `include/layers/Screen.h:40` | `src/layers/Screen.cpp:61` |
| `Screen::eraseDisplay` | method | `include/layers/Screen.h:41` | `src/layers/Screen.cpp:65` |
| `Screen::eraseLine` | method | `include/layers/Screen.h:42` | `src/layers/Screen.cpp:69` |
| `Screen::deleteCharacters` | method | `include/layers/Screen.h:43` | `src/layers/Screen.cpp:73` |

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
| `Shell::~Shell` | destructor | `include/core/Shell.h:12` | `src/core/Shell.cpp:13` |
| `Shell::Shell` | copy constructor | `include/core/Shell.h:13` | deleted |
| `Shell::operator=` | copy assignment | `include/core/Shell.h:14` | deleted |
| `Shell::spawn` | method | `include/core/Shell.h:16` | `src/core/Shell.cpp:17` |
| `Shell::read` | method | `include/core/Shell.h:17` | `src/core/Shell.cpp:41` |
| `Shell::write` | method | `include/core/Shell.h:18` | `src/core/Shell.cpp:71` |
| `Shell::setWindowSize` | method | `include/core/Shell.h:19` | `src/core/Shell.cpp:77` |
| `Shell::close` | method | `include/core/Shell.h:20` | `src/core/Shell.cpp:88` |
| `Shell::fd` | method | `include/core/Shell.h:21` | `src/core/Shell.cpp:101` |
| `Shell::exited` | method | `include/core/Shell.h:22` | `src/core/Shell.cpp:105` |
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
| `wxTerminal::wxTerminal` | constructor | `include/gui/wxTerminal.h:18` | `src/gui/wxTerminal.cpp:13` |
| `wxTerminal::~wxTerminal` | destructor | `include/gui/wxTerminal.h:19` | `src/gui/wxTerminal.cpp:36` |
| `wxTerminal::OnReadWaiting` | override | `include/gui/wxTerminal.h:21` | `src/gui/wxTerminal.cpp:41` |
| `wxTerminal::OnWriteWaiting` | override | `include/gui/wxTerminal.h:22` | inline (empty) |
| `wxTerminal::OnExceptionWaiting` | override | `include/gui/wxTerminal.h:23` | `src/gui/wxTerminal.cpp:61` |
| `wxTerminal::render` | method | `include/gui/wxTerminal.h:25` | `src/gui/wxTerminal.cpp:74` |
| `wxTerminal::processKeyPress` | method | `include/gui/wxTerminal.h:26` | `src/gui/wxTerminal.cpp:105` |
| `wxTerminal::onResize` | method | `include/gui/wxTerminal.h:27` | `src/gui/wxTerminal.cpp:140` |
| `wxTerminal::onMouseWheel` | method | `include/gui/wxTerminal.h:28` | `src/gui/wxTerminal.cpp:145` |
| `wxTerminal::setBackground` | method | `include/gui/wxTerminal.h:30` | `src/gui/wxTerminal.cpp:161` |
| `wxTerminal::setFont` | method | `include/gui/wxTerminal.h:31` | `src/gui/wxTerminal.cpp:170` |
| `wxTerminal::onShellExit` | method | `include/gui/wxTerminal.h:34` | `src/gui/wxTerminal.cpp:65` |
| `wxTerminal::fitGridToWindow` | method | `include/gui/wxTerminal.h:35` | `src/gui/wxTerminal.cpp:187` |
