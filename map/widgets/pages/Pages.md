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
| `Pages::current` | method | `include/widgets/pages/Pages.h:29` | `src/widgets/pages/Pages.cpp:30` |
| `Pages::multiplePages` | pure virtual | `include/widgets/pages/Pages.h:30` | — |
| `Pages::closeCurrent` | method | `include/widgets/pages/Pages.h:31` | `src/widgets/pages/Pages.cpp:35` |
| `Pages::closeAll` | method | `include/widgets/pages/Pages.h:32` | `src/widgets/pages/Pages.cpp:43` |
| `Pages::selectNext` | virtual method (no-op) | `include/widgets/pages/Pages.h:33` | `src/widgets/pages/Pages.cpp:52` |
| `Pages::selectPrevious` | virtual method (no-op) | `include/widgets/pages/Pages.h:34` | `src/widgets/pages/Pages.cpp:55` |
| `Pages::select` | virtual method (no-op) | `include/widgets/pages/Pages.h:35` | `src/widgets/pages/Pages.cpp:58` |
| `Pages::insertPage` | pure virtual | `include/widgets/pages/Pages.h:38` | — |
| `Pages::detachPage` | pure virtual | `include/widgets/pages/Pages.h:39` | — |
| `Pages::currentPage` | pure virtual | `include/widgets/pages/Pages.h:40` | — |
| `Pages::requestClose` | method | `include/widgets/pages/Pages.h:42` | `src/widgets/pages/Pages.cpp:61` |
| `Pages::removePage` | method | `include/widgets/pages/Pages.h:43` | `src/widgets/pages/Pages.cpp:68` |
| `Pages::onCloseRequest` | method | `include/widgets/pages/Pages.h:46` | `src/widgets/pages/Pages.cpp:86` |
