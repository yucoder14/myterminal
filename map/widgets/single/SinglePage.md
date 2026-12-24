# `include/widgets/single/SinglePage.h` / `src/widgets/single/SinglePage.cpp`

[Back to the index](../../../MAP.md)

Class template. Its methods are defined in `src/widgets/single/SinglePage.cpp` inside `#ifdef MYTERMINAL_SINGLEPAGE_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `SinglePage<Page>` | class template | `include/widgets/single/SinglePage.h:13` | — |
| `SinglePage::MULTIPLE_PAGES` | constant | `include/widgets/single/SinglePage.h:17` | — |
| `SinglePage::SinglePage` | constructor | `include/widgets/single/SinglePage.h:19` | inline |
| `SinglePage::addPage` | method | `include/widgets/single/SinglePage.h:26` | `src/widgets/single/SinglePage.cpp:10` |
| `SinglePage::closeCurrent` | method | `include/widgets/single/SinglePage.h:28` | `src/widgets/single/SinglePage.cpp:21` |
| `SinglePage::closeAll` | method | `include/widgets/single/SinglePage.h:29` | `src/widgets/single/SinglePage.cpp:30` |
| `SinglePage::selectNext` | method | `include/widgets/single/SinglePage.h:30` | `src/widgets/single/SinglePage.cpp:35` |
| `SinglePage::selectPrevious` | method | `include/widgets/single/SinglePage.h:31` | `src/widgets/single/SinglePage.cpp:38` |
| `SinglePage::select` | method | `include/widgets/single/SinglePage.h:32` | `src/widgets/single/SinglePage.cpp:41` |
| `SinglePage::removePage` | method | `include/widgets/single/SinglePage.h:35` | `src/widgets/single/SinglePage.cpp:44` |
| `SinglePage::onCloseRequest` | method | `include/widgets/single/SinglePage.h:36` | `src/widgets/single/SinglePage.cpp:66` |
