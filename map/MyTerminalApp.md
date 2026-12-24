# `include/MyTerminalApp.h` / `src/MyTerminalApp.cpp` / `src/Main.cpp`

[Back to the index](../MAP.md)

`MyTerminalApp` is a plain class. It holds each window's container as a `Pages<Pane>` and creates a `Books<Pane>`, or a `SinglePage<Pane>` when launched with `--single`. `src/Main.cpp` only implements the app.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `MyTerminalApp` | class | `include/MyTerminalApp.h:14` | — |
| `MyTerminalApp::OnInit` | override | `include/MyTerminalApp.h:16` | `src/MyTerminalApp.cpp:15` |
| `MyTerminalApp::SINGLE_PAGE_FLAG` | constant | `include/MyTerminalApp.h:18` | in header |
| `MyTerminalApp::AppWindow` | struct (`frame`, `pages`, `panes`) | `include/MyTerminalApp.h:21` | — |
| `MyTerminalApp::newWindow` | method | `include/MyTerminalApp.h:27` | `src/MyTerminalApp.cpp:31` |
| `MyTerminalApp::newPane` | method | `include/MyTerminalApp.h:28` | `src/MyTerminalApp.cpp:49` |
| `MyTerminalApp::newTab` | method | `include/MyTerminalApp.h:29` | `src/MyTerminalApp.cpp:61` |
| `MyTerminalApp::closeWindow` | method | `include/MyTerminalApp.h:30` | `src/MyTerminalApp.cpp:69` |
| `MyTerminalApp::closeAllWindows` | method | `include/MyTerminalApp.h:31` | `src/MyTerminalApp.cpp:80` |
| `MyTerminalApp::bindMenu` | method | `include/MyTerminalApp.h:32` | `src/MyTerminalApp.cpp:90` |
| `MyTerminalApp::makeMenuBar` | method | `include/MyTerminalApp.h:33` | `src/MyTerminalApp.cpp:119` |
| `MyTerminalApp::makePages` | method | `include/MyTerminalApp.h:34` | `src/MyTerminalApp.cpp:145` |
| `MyTerminalApp::onPageRemoved` | method | `include/MyTerminalApp.h:35` | `src/MyTerminalApp.cpp:152` |
| `MyTerminalApp::onPagesEmpty` | method | `include/MyTerminalApp.h:36` | `src/MyTerminalApp.cpp:166` |
| `MyTerminalApp::findWindow` | method | `include/MyTerminalApp.h:37` | `src/MyTerminalApp.cpp:173` |
| `MyTerminalApp::windows` | member | `include/MyTerminalApp.h:39` | — |
| `MyTerminalApp::single_page` | member | `include/MyTerminalApp.h:40` | — |
| `wxIMPLEMENT_APP(MyTerminalApp)` | wx macro | — | `src/Main.cpp:3` |
