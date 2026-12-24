# `include/widgets/pages/SinglePage.h` / `src/widgets/pages/SinglePage.cpp`

[Back to the index](../../../MAP.md)

Class template, a `wxPanel` and a [`Pages<Page>`](Pages.md). Its methods are defined in `src/widgets/pages/SinglePage.cpp` inside `#ifdef MYTERMINAL_SINGLEPAGE_TEMPLATE`, and the header includes that file at its end. Compiled on its own, the `.cpp` is empty.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `SinglePage<Page>` | class template | `include/widgets/pages/SinglePage.h:11` | — |
| `SinglePage::MULTIPLE_PAGES` | constant | `include/widgets/pages/SinglePage.h:13` | — |
| `SinglePage::SinglePage` | constructor | `include/widgets/pages/SinglePage.h:15` | inline |
| `SinglePage::insertPage` | override | `include/widgets/pages/SinglePage.h:22` | `src/widgets/pages/SinglePage.cpp:6` |
| `SinglePage::detachPage` | override | `include/widgets/pages/SinglePage.h:23` | `src/widgets/pages/SinglePage.cpp:16` |
| `SinglePage::currentPage` | override | `include/widgets/pages/SinglePage.h:24` | `src/widgets/pages/SinglePage.cpp:26` |
