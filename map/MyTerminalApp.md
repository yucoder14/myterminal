# `include/MyTerminalApp.h` / `src/MyTerminalApp.cpp` / `src/Main.cpp`

[Back to the index](../MAP.md)

`MyTerminalApp` is a class template. Its methods are defined in `src/MyTerminalApp.cpp` inside `#ifdef MYTERMINAL_MYTERMINALAPP_TEMPLATE`, and the header includes that file at its end. The `#else` branch of the same file is the ordinary definition of `WindowDestroyer`. `src/Main.cpp` picks the container (`MYTERMINAL_TABS`) and implements the app.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `WindowDestroyer` | struct | `include/MyTerminalApp.h:11` | — |
| `WindowDestroyer::WindowDestroyer` | constructors (default; from `std::default_delete<Window>`) | `include/MyTerminalApp.h:12`, `:14` | inline |
| `WindowDestroyer::operator()` | method | `include/MyTerminalApp.h:16` | `src/MyTerminalApp.cpp:154` |
| `MyTerminalApp<Container>` | class template | `include/MyTerminalApp.h:20` | — |
| `MyTerminalApp::AppWindow` | struct | `include/MyTerminalApp.h:25` | — |
| `MyTerminalApp::OnInit` | override | `include/MyTerminalApp.h:22` | `src/MyTerminalApp.cpp:14` |
| `MyTerminalApp::newWindow` | method | `include/MyTerminalApp.h:31` | `src/MyTerminalApp.cpp:25` |
| `MyTerminalApp::newTerminal` | method | `include/MyTerminalApp.h:32` | `src/MyTerminalApp.cpp:44` |
| `MyTerminalApp::newTab` | method | `include/MyTerminalApp.h:33` | `src/MyTerminalApp.cpp:52` |
| `MyTerminalApp::closeWindow` | method | `include/MyTerminalApp.h:34` | `src/MyTerminalApp.cpp:61` |
| `MyTerminalApp::closeAllWindows` | method | `include/MyTerminalApp.h:35` | `src/MyTerminalApp.cpp:73` |
| `MyTerminalApp::bindMenu` | method | `include/MyTerminalApp.h:36` | `src/MyTerminalApp.cpp:84` |
| `MyTerminalApp::makeMenuBar` | method | `include/MyTerminalApp.h:37` | `src/MyTerminalApp.cpp:97` |
| `MyTerminalApp::onPageRemoved` | method | `include/MyTerminalApp.h:38` | `src/MyTerminalApp.cpp:121` |
| `MyTerminalApp::onPagesEmpty` | method | `include/MyTerminalApp.h:39` | `src/MyTerminalApp.cpp:136` |
| `MyTerminalApp::findWindow` | method | `include/MyTerminalApp.h:40` | `src/MyTerminalApp.cpp:144` |
| `App` | type alias | — | `src/Main.cpp:5` (tabs), `:8` (single page) |
| `wxIMPLEMENT_APP(App)` | wx macro | — | `src/Main.cpp:11` |
