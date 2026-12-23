# Design paradigms

[← Architecture](../ARCHITECTURE.md)

| Paradigm | Where | Why |
|---|---|---|
| **Layered architecture, with the model kept apart from the view** | the GUI, controller, parsing and model layers (see [ARCHITECTURE.md](../ARCHITECTURE.md)) | The terminal core has no dependency on the GUI toolkit, so it can be tested on its own and the toolkit can be replaced. |
| **Single-threaded, event-driven I/O (reactor)** | `wxEventLoopBase::AddSourceForFD` registers `shell.fd()`; `wxTerminal` implements `wxEventLoopSourceHandler::OnReadWaiting` | The OS event loop (kqueue on macOS) wakes the app only when the shell has written something, so the app uses no CPU while idle. The earlier 1 ms timer caused about 1000 wake-ups a second. Everything, the grid included, still runs on the wx main thread, so no locks are needed. `notes.md` records that `wxThread` was considered and rejected for this reason. |
| **Pipeline / producer–consumer** | bytes → `PtyParser::parse` → `std::deque<PtyData>` → `formatRawData` → `Screen` → `render` | Each stage has one job. The queue separates tokenizing from applying the tokens. |
| **Finite state machine** | `PtyParser` (normal / `esc` / `csi` states, private members) | Escape sequences arrive one byte at a time and are a regular language. A state machine is the simplest correct way to recognize them. |
| **Dispatch tables of pointers to member functions** | `TOKEN_HANDLERS` (`PtyDataType` → `void (Screen::*)(const PtyData &)`) and `CSI_HANDLERS` (final byte → `void (Screen::*)(const ParsedAnsi &)`) together in `include/layers/Handlers.h` | Every handler of a table takes the same argument, so the table holds plain member pointers with no adapters. Supporting a new control character or CSI command means adding one `Screen` method and one table entry. `ANSI` tokens and private modes are the exceptions, handled in `RenderGrid` because they may switch screens. |
| **RAII** | `Shell` (non-copyable) | The destructor hangs up the shell (`SIGHUP`), reaps it and closes the pty, so every way out of `wxTerminal` cleans up the child process. `close()` is idempotent and is also called directly when the shell exits on its own. |
| **Polymorphic interface** | abstract `Screen`, implemented by `LineBuffer` and `Grid` | The main screen (reflow, scrollback) and the alternate screen (fixed grid) behave differently, but `RenderGrid` and `render` treat them the same way. |
| **Template method** | the non-virtual `Screen` handlers (`onTab`, `cursorUp`, `eraseDisplay`, …) built on the virtual primitives (`moveCursor`, `eraseInDisplay`, …) | Argument defaults and cursor arithmetic are written once and shared by both screens. Each screen implements only the small set of primitives. |
| **State switched through a pointer** | `RenderGrid::active` → `main_screen` or `alt_screen` | Every operation acts on "the active screen" without checking which one it is. |
| **Logical lines plus layout at draw time (reflow)** | `LineBuffer::layout` | The stored data does not depend on the width, so a resize only changes how lines wrap and never corrupts the buffer. Scrolling is just a matter of which lines are at the bottom. |
| **Immediate-mode rendering** | `render` redraws every visible cell on each paint event | Simple, and always matches the model, so there is no dirty-region tracking to get wrong. Fast enough at terminal grid sizes. |
| **Dynamic event binding** | `Bind(wxEVT_…, &wxTerminal::…, this)` | The modern wx style, used instead of static event tables. Handlers are ordinary member functions. |
| **Echo-driven input** | `processKeyPress` only writes to the pty | The terminal's line discipline and the shell decide what appears on screen, as in a real terminal. |
| **C-style interfaces** | plain structs, output parameters passed by reference (`Screen::cursor`), POSIX calls | Close to the POSIX APIs the program wraps. Pointers are used only where a reference cannot be (see [conventions.md](conventions.md)). |
