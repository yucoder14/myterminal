# `include/widgets/WindowDestroyer.h` / `src/widgets/WindowDestroyer.cpp`

[Back to the index](../../MAP.md)

The `std::unique_ptr` deleter for wx windows that the app or a widget owns: it calls `Destroy()` instead of `delete`.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `WindowDestroyer` | struct | `include/widgets/WindowDestroyer.h:8` | — |
| `WindowDestroyer::WindowDestroyer` | constructors (default; from `std::default_delete<Window>`) | `include/widgets/WindowDestroyer.h:9`, `:11` | inline |
| `WindowDestroyer::operator()` | method | `include/widgets/WindowDestroyer.h:13` | `src/widgets/WindowDestroyer.cpp:3` |
