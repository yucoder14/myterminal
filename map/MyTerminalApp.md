# `include/MyTerminalApp.h` / `src/MyTerminalApp.cpp` / `src/Main.cpp`

[Back to the index](../MAP.md)

`MyTerminalApp` is a class template. Its methods are defined in `src/MyTerminalApp.cpp` inside `#ifdef MYTERMINAL_MYTERMINALAPP_TEMPLATE`, and the header includes that file at its end. The `#else` branch of the same file is the ordinary definition of `WindowDestroyer`. `src/Main.cpp` picks the container (`MYTERMINAL_TABS`) and implements the app.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `WindowDestroyer` | struct | `include/MyTerminalApp.h:11` | — |
| `WindowDestroyer::operator()` | method | `include/MyTerminalApp.h:12` | `src/MyTerminalApp.cpp:138` |
| `MyTerminalApp<Container>` | class template | `include/MyTerminalApp.h:16` | — |
| `MyTerminalApp::AppWindow` | struct | `include/MyTerminalApp.h:21` | — |
| `MyTerminalApp::OnInit` | override | `include/MyTerminalApp.h:18` | `src/MyTerminalApp.cpp:12` |
| `MyTerminalApp::newWindow` | method | `include/MyTerminalApp.h:26` | `src/MyTerminalApp.cpp:23` |
| `MyTerminalApp::newTerminal` | method | `include/MyTerminalApp.h:27` | `src/MyTerminalApp.cpp:40` |
| `MyTerminalApp::newTab` | method | `include/MyTerminalApp.h:28` | `src/MyTerminalApp.cpp:46` |
| `MyTerminalApp::closeWindow` | method | `include/MyTerminalApp.h:29` | `src/MyTerminalApp.cpp:55` |
| `MyTerminalApp::closeAllWindows` | method | `include/MyTerminalApp.h:30` | `src/MyTerminalApp.cpp:67` |
| `MyTerminalApp::bindMenu` | method | `include/MyTerminalApp.h:31` | `src/MyTerminalApp.cpp:78` |
| `MyTerminalApp::makeMenuBar` | method | `include/MyTerminalApp.h:32` | `src/MyTerminalApp.cpp:91` |
| `MyTerminalApp::onPageRemoved` | method | `include/MyTerminalApp.h:33` | `src/MyTerminalApp.cpp:115` |
| `MyTerminalApp::onPagesEmpty` | method | `include/MyTerminalApp.h:34` | `src/MyTerminalApp.cpp:125` |
| `App` | type alias | — | `src/Main.cpp:5` (tabs), `:8` (single page) |
| `wxIMPLEMENT_APP(App)` | wx macro | — | `src/Main.cpp:11` |
