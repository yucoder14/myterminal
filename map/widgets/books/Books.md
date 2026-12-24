# `include/widgets/books/Books.h` / `src/widgets/books/Books.cpp`

[Back to the index](../../../MAP.md)

Class template. Its methods are defined in `src/widgets/books/Books.cpp` inside `#ifdef MYTERMINAL_BOOKS_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Books<Page>` | class template | `include/widgets/books/Books.h:14` | — |
| `Books::MULTIPLE_PAGES` | constant | `include/widgets/books/Books.h:18` | — |
| `Books::Books` | constructor | `include/widgets/books/Books.h:20` | inline |
| `Books::addPage` | method | `include/widgets/books/Books.h:28` | `src/widgets/books/Books.cpp:10` |
| `Books::closeCurrent` | method | `include/widgets/books/Books.h:30` | `src/widgets/books/Books.cpp:18` |
| `Books::closeAll` | method | `include/widgets/books/Books.h:31` | `src/widgets/books/Books.cpp:26` |
| `Books::selectNext` | method | `include/widgets/books/Books.h:32` | `src/widgets/books/Books.cpp:33` |
| `Books::selectPrevious` | method | `include/widgets/books/Books.h:33` | `src/widgets/books/Books.cpp:38` |
| `Books::select` | method | `include/widgets/books/Books.h:34` | `src/widgets/books/Books.cpp:43` |
| `Books::requestClose` | method | `include/widgets/books/Books.h:37` | `src/widgets/books/Books.cpp:50` |
| `Books::removePageAt` | method | `include/widgets/books/Books.h:38` | `src/widgets/books/Books.cpp:57` |
| `Books::onCloseRequest` | method | `include/widgets/books/Books.h:39` | `src/widgets/books/Books.cpp:74` |
| `Books::onTabClose` | method | `include/widgets/books/Books.h:40` | `src/widgets/books/Books.cpp:82` |
| `Books::onPageChanged` | method | `include/widgets/books/Books.h:41` | `src/widgets/books/Books.cpp:91` |
