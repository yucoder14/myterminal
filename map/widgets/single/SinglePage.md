# `include/widgets/single/SinglePage.h` / `src/widgets/single/SinglePage.cpp`

[Back to the index](../../../MAP.md)

Class template. Its methods are defined in `src/widgets/single/SinglePage.cpp` inside `#ifdef MYTERMINAL_SINGLEPAGE_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `SinglePage<Page>` | class template | `include/widgets/single/SinglePage.h:12` | — |
| `SinglePage::MULTIPLE_PAGES` | constant | `include/widgets/single/SinglePage.h:16` | — |
| `SinglePage::SinglePage` | constructor | `include/widgets/single/SinglePage.h:18` | inline |
| `SinglePage::addPage` | method | `include/widgets/single/SinglePage.h:25` | `src/widgets/single/SinglePage.cpp:9` |
| `SinglePage::closeCurrent` | method | `include/widgets/single/SinglePage.h:27` | `src/widgets/single/SinglePage.cpp:19` |
| `SinglePage::closeAll` | method | `include/widgets/single/SinglePage.h:28` | `src/widgets/single/SinglePage.cpp:28` |
| `SinglePage::selectNext` | method | `include/widgets/single/SinglePage.h:29` | `src/widgets/single/SinglePage.cpp:33` |
| `SinglePage::selectPrevious` | method | `include/widgets/single/SinglePage.h:30` | `src/widgets/single/SinglePage.cpp:36` |
| `SinglePage::select` | method | `include/widgets/single/SinglePage.h:31` | `src/widgets/single/SinglePage.cpp:39` |
| `SinglePage::removePage` | method | `include/widgets/single/SinglePage.h:34` | `src/widgets/single/SinglePage.cpp:42` |
| `SinglePage::onCloseRequest` | method | `include/widgets/single/SinglePage.h:35` | `src/widgets/single/SinglePage.cpp:64` |
