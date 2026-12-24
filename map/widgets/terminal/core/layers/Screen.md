# `include/widgets/terminal/core/layers/Screen.h` / `src/widgets/terminal/core/layers/Screen.cpp`

[Back to the index](../../../../../MAP.md)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Screen` | class | `include/widgets/terminal/core/layers/Screen.h:11` | — |
| `Screen::~Screen` | destructor | `include/widgets/terminal/core/layers/Screen.h:13` | defaulted |
| `Screen::putChar` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:15` | overridden in `LineBuffer`, `Grid` |
| `Screen::combineChar` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:16` | overridden in `LineBuffer`, `Grid` |
| `Screen::lineFeed` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:17` | overridden in `LineBuffer`, `Grid` |
| `Screen::reverseIndex` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:18` | overridden in `LineBuffer`, `Grid` |
| `Screen::carriageReturn` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:19` | overridden in `LineBuffer`, `Grid` |
| `Screen::backspace` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:20` | overridden in `LineBuffer`, `Grid` |
| `Screen::moveCursor` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:21` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInLine` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:22` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseInDisplay` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:23` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteChars` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:24` | overridden in `LineBuffer`, `Grid` |
| `Screen::insertChars` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:25` | overridden in `LineBuffer`, `Grid` |
| `Screen::eraseChars` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:26` | overridden in `LineBuffer`, `Grid` |
| `Screen::setScrollRegion` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:27` | overridden in `LineBuffer`, `Grid` |
| `Screen::insertRows` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:28` | overridden in `LineBuffer`, `Grid` |
| `Screen::deleteRows` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:29` | overridden in `LineBuffer`, `Grid` |
| `Screen::scrollRegionUp` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:30` | overridden in `LineBuffer`, `Grid` |
| `Screen::scrollRegionDown` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:31` | overridden in `LineBuffer`, `Grid` |
| `Screen::cellAt` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:33` | overridden in `LineBuffer`, `Grid` |
| `Screen::cursor` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:34` | overridden in `LineBuffer`, `Grid` |
| `Screen::resize` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:35` | overridden in `LineBuffer`, `Grid` |
| `Screen::rowCount` | pure virtual | `include/widgets/terminal/core/layers/Screen.h:36` | overridden in `LineBuffer`, `Grid` |
| `Screen::setPen` | method | `include/widgets/terminal/core/layers/Screen.h:38` | `src/widgets/terminal/core/layers/Screen.cpp:6` |
| `Screen::onPrintable` | method | `include/widgets/terminal/core/layers/Screen.h:40` | `src/widgets/terminal/core/layers/Screen.cpp:20` |
| `Screen::onBackspace` | method | `include/widgets/terminal/core/layers/Screen.h:41` | `src/widgets/terminal/core/layers/Screen.cpp:29` |
| `Screen::onTab` | method | `include/widgets/terminal/core/layers/Screen.h:42` | `src/widgets/terminal/core/layers/Screen.cpp:33` |
| `Screen::onCarriageReturn` | method | `include/widgets/terminal/core/layers/Screen.h:43` | `src/widgets/terminal/core/layers/Screen.cpp:39` |
| `Screen::onNewline` | method | `include/widgets/terminal/core/layers/Screen.h:44` | `src/widgets/terminal/core/layers/Screen.cpp:43` |
| `Screen::onEscape` | method | `include/widgets/terminal/core/layers/Screen.h:45` | `src/widgets/terminal/core/layers/Screen.cpp:47` |
| `Screen::cursorUp` | method | `include/widgets/terminal/core/layers/Screen.h:47` | `src/widgets/terminal/core/layers/Screen.cpp:73` |
| `Screen::cursorDown` | method | `include/widgets/terminal/core/layers/Screen.h:48` | `src/widgets/terminal/core/layers/Screen.cpp:79` |
| `Screen::cursorForward` | method | `include/widgets/terminal/core/layers/Screen.h:49` | `src/widgets/terminal/core/layers/Screen.cpp:85` |
| `Screen::cursorBackward` | method | `include/widgets/terminal/core/layers/Screen.h:50` | `src/widgets/terminal/core/layers/Screen.cpp:91` |
| `Screen::cursorToColumn` | method | `include/widgets/terminal/core/layers/Screen.h:51` | `src/widgets/terminal/core/layers/Screen.cpp:97` |
| `Screen::cursorToRow` | method | `include/widgets/terminal/core/layers/Screen.h:52` | `src/widgets/terminal/core/layers/Screen.cpp:103` |
| `Screen::cursorToPosition` | method | `include/widgets/terminal/core/layers/Screen.h:53` | `src/widgets/terminal/core/layers/Screen.cpp:109` |
| `Screen::eraseDisplay` | method | `include/widgets/terminal/core/layers/Screen.h:54` | `src/widgets/terminal/core/layers/Screen.cpp:113` |
| `Screen::eraseLine` | method | `include/widgets/terminal/core/layers/Screen.h:55` | `src/widgets/terminal/core/layers/Screen.cpp:117` |
| `Screen::deleteCharacters` | method | `include/widgets/terminal/core/layers/Screen.h:56` | `src/widgets/terminal/core/layers/Screen.cpp:121` |
| `Screen::insertCharacters` | method | `include/widgets/terminal/core/layers/Screen.h:57` | `src/widgets/terminal/core/layers/Screen.cpp:125` |
| `Screen::eraseCharacters` | method | `include/widgets/terminal/core/layers/Screen.h:58` | `src/widgets/terminal/core/layers/Screen.cpp:129` |
| `Screen::setMargins` | method | `include/widgets/terminal/core/layers/Screen.h:59` | `src/widgets/terminal/core/layers/Screen.cpp:133` |
| `Screen::insertLines` | method | `include/widgets/terminal/core/layers/Screen.h:60` | `src/widgets/terminal/core/layers/Screen.cpp:138` |
| `Screen::deleteLines` | method | `include/widgets/terminal/core/layers/Screen.h:61` | `src/widgets/terminal/core/layers/Screen.cpp:142` |
| `Screen::scrollContentUp` | method | `include/widgets/terminal/core/layers/Screen.h:62` | `src/widgets/terminal/core/layers/Screen.cpp:146` |
| `Screen::scrollContentDown` | method | `include/widgets/terminal/core/layers/Screen.h:63` | `src/widgets/terminal/core/layers/Screen.cpp:150` |
| `Screen::getPen` | method | `include/widgets/terminal/core/layers/Screen.h:66` | `src/widgets/terminal/core/layers/Screen.cpp:10` |
| `Screen::blankCell` | method | `include/widgets/terminal/core/layers/Screen.h:67` | `src/widgets/terminal/core/layers/Screen.cpp:14` |
