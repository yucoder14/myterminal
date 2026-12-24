# `include/widgets/pages/Pages.h` / `src/widgets/pages/Pages.cpp`

[Back to the index](../../../MAP.md)

Abstract class template, the base of `Books` and `SinglePage`. It is not a `wxWindow`: it holds the derived container's window as `self`. The app uses it as `Pages<Pane>`. Its methods are defined in `src/widgets/pages/Pages.cpp` inside `#ifdef MYTERMINAL_PAGES_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Pages<Page>` | class template | `include/widgets/pages/Pages.h:13` | — |
| `Pages::Pages` | constructor | `include/widgets/pages/Pages.h:17` | inline |
| `Pages::~Pages` | virtual destructor | `include/widgets/pages/Pages.h:21` | `src/widgets/pages/Pages.cpp:10` |
| `Pages::Pages` | copy constructor | `include/widgets/pages/Pages.h:22` | deleted |
| `Pages::operator=` | copy assignment | `include/widgets/pages/Pages.h:23` | deleted |
| `Pages::addPage<Concrete>` | method template | `include/widgets/pages/Pages.h:26` | `src/widgets/pages/Pages.cpp:16` |
| `Pages::window` | method | `include/widgets/pages/Pages.h:28` | `src/widgets/pages/Pages.cpp:25` |
| `Pages::multiplePages` | pure virtual | `include/widgets/pages/Pages.h:29` | — |
| `Pages::closeCurrent` | method | `include/widgets/pages/Pages.h:30` | `src/widgets/pages/Pages.cpp:30` |
| `Pages::closeAll` | method | `include/widgets/pages/Pages.h:31` | `src/widgets/pages/Pages.cpp:38` |
| `Pages::selectNext` | virtual method (no-op) | `include/widgets/pages/Pages.h:32` | `src/widgets/pages/Pages.cpp:47` |
| `Pages::selectPrevious` | virtual method (no-op) | `include/widgets/pages/Pages.h:33` | `src/widgets/pages/Pages.cpp:50` |
| `Pages::select` | virtual method (no-op) | `include/widgets/pages/Pages.h:34` | `src/widgets/pages/Pages.cpp:53` |
| `Pages::insertPage` | pure virtual | `include/widgets/pages/Pages.h:37` | — |
| `Pages::detachPage` | pure virtual | `include/widgets/pages/Pages.h:38` | — |
| `Pages::currentPage` | pure virtual | `include/widgets/pages/Pages.h:39` | — |
| `Pages::requestClose` | method | `include/widgets/pages/Pages.h:41` | `src/widgets/pages/Pages.cpp:56` |
| `Pages::removePage` | method | `include/widgets/pages/Pages.h:42` | `src/widgets/pages/Pages.cpp:63` |
| `Pages::onCloseRequest` | method | `include/widgets/pages/Pages.h:45` | `src/widgets/pages/Pages.cpp:81` |
