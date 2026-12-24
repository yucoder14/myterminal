# `include/widgets/books/Books.h` / `src/widgets/books/Books.cpp`

[Back to the index](../../../MAP.md)

Class template. Its methods are defined in `src/widgets/books/Books.cpp` inside `#ifdef MYTERMINAL_BOOKS_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `Books<Page>` | class template | `include/widgets/books/Books.h:13` | — |
| `Books::MULTIPLE_PAGES` | constant | `include/widgets/books/Books.h:17` | — |
| `Books::Books` | constructor | `include/widgets/books/Books.h:19` | inline |
| `Books::addPage` | method | `include/widgets/books/Books.h:27` | `src/widgets/books/Books.cpp:9` |
| `Books::closeCurrent` | method | `include/widgets/books/Books.h:29` | `src/widgets/books/Books.cpp:17` |
| `Books::closeAll` | method | `include/widgets/books/Books.h:30` | `src/widgets/books/Books.cpp:25` |
| `Books::selectNext` | method | `include/widgets/books/Books.h:31` | `src/widgets/books/Books.cpp:32` |
| `Books::selectPrevious` | method | `include/widgets/books/Books.h:32` | `src/widgets/books/Books.cpp:37` |
| `Books::select` | method | `include/widgets/books/Books.h:33` | `src/widgets/books/Books.cpp:42` |
| `Books::requestClose` | method | `include/widgets/books/Books.h:36` | `src/widgets/books/Books.cpp:49` |
| `Books::removePageAt` | method | `include/widgets/books/Books.h:37` | `src/widgets/books/Books.cpp:56` |
| `Books::onCloseRequest` | method | `include/widgets/books/Books.h:38` | `src/widgets/books/Books.cpp:73` |
| `Books::onTabClose` | method | `include/widgets/books/Books.h:39` | `src/widgets/books/Books.cpp:81` |
| `Books::onPageChanged` | method | `include/widgets/books/Books.h:40` | `src/widgets/books/Books.cpp:90` |
