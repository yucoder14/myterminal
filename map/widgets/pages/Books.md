# `include/widgets/pages/Books.h` / `src/widgets/pages/Books.cpp`

[Back to the index](../../../MAP.md)

Class template, a `wxAuiNotebook` and a [`Pages<Page>`](Pages.md). Its methods are defined in `src/widgets/pages/Books.cpp` inside `#ifdef MYTERMINAL_BOOKS_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Books<Page>` | class template | `include/widgets/pages/Books.h:12` | — |
| `Books::MULTIPLE_PAGES` | constant | `include/widgets/pages/Books.h:14` | — |
| `Books::TAB_STYLE` | constant | `include/widgets/pages/Books.h:15` | — |
| `Books::Books` | constructor | `include/widgets/pages/Books.h:17` | inline |
| `Books::selectNext` | override | `include/widgets/pages/Books.h:24` | `src/widgets/pages/Books.cpp:6` |
| `Books::selectPrevious` | override | `include/widgets/pages/Books.h:25` | `src/widgets/pages/Books.cpp:11` |
| `Books::select` | override | `include/widgets/pages/Books.h:26` | `src/widgets/pages/Books.cpp:16` |
| `Books::insertPage` | override | `include/widgets/pages/Books.h:29` | `src/widgets/pages/Books.cpp:23` |
| `Books::detachPage` | override | `include/widgets/pages/Books.h:30` | `src/widgets/pages/Books.cpp:28` |
| `Books::currentPage` | override | `include/widgets/pages/Books.h:31` | `src/widgets/pages/Books.cpp:38` |
| `Books::onTabClose` | method | `include/widgets/pages/Books.h:34` | `src/widgets/pages/Books.cpp:43` |
| `Books::onPageChanged` | method | `include/widgets/pages/Books.h:35` | `src/widgets/pages/Books.cpp:52` |
