# `include/widgets/pages/Pages.h` / `src/widgets/pages/Pages.cpp`

[Back to the index](../../../MAP.md)

Abstract class template, the base of `Books` and `SinglePage`. It is not a `wxWindow`: it holds the derived container's window as `self`. Its methods are defined in `src/widgets/pages/Pages.cpp` inside `#ifdef MYTERMINAL_PAGES_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Pages<Page>` | class template | `include/widgets/pages/Pages.h:13` | — |
| `Pages::Pages` | constructor | `include/widgets/pages/Pages.h:17` | inline |
| `Pages::~Pages` | virtual destructor | `include/widgets/pages/Pages.h:21` | `src/widgets/pages/Pages.cpp:9` |
| `Pages::Pages` | copy constructor | `include/widgets/pages/Pages.h:22` | deleted |
| `Pages::operator=` | copy assignment | `include/widgets/pages/Pages.h:23` | deleted |
| `Pages::addPage` | method template | `include/widgets/pages/Pages.h:26` | `src/widgets/pages/Pages.cpp:15` |
| `Pages::closeCurrent` | method | `include/widgets/pages/Pages.h:28` | `src/widgets/pages/Pages.cpp:23` |
| `Pages::closeAll` | method | `include/widgets/pages/Pages.h:29` | `src/widgets/pages/Pages.cpp:31` |
| `Pages::selectNext` | virtual method (no-op) | `include/widgets/pages/Pages.h:30` | `src/widgets/pages/Pages.cpp:40` |
| `Pages::selectPrevious` | virtual method (no-op) | `include/widgets/pages/Pages.h:31` | `src/widgets/pages/Pages.cpp:43` |
| `Pages::select` | virtual method (no-op) | `include/widgets/pages/Pages.h:32` | `src/widgets/pages/Pages.cpp:46` |
| `Pages::insertPage` | pure virtual | `include/widgets/pages/Pages.h:35` | — |
| `Pages::detachPage` | pure virtual | `include/widgets/pages/Pages.h:36` | — |
| `Pages::currentPage` | pure virtual | `include/widgets/pages/Pages.h:37` | — |
| `Pages::requestClose` | method | `include/widgets/pages/Pages.h:39` | `src/widgets/pages/Pages.cpp:49` |
| `Pages::removePage` | method | `include/widgets/pages/Pages.h:40` | `src/widgets/pages/Pages.cpp:56` |
| `Pages::onCloseRequest` | method | `include/widgets/pages/Pages.h:43` | `src/widgets/pages/Pages.cpp:74` |
