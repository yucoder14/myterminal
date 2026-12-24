# Known gaps and sharp edges

[← Architecture](../ARCHITECTURE.md)

Things that are part of the current wiring and that anyone changing the code should know about.

## Input and output

- **The return value of `write()` is not checked** in `wxTerminal::type`, so a partial or failed write to the pty is silently dropped.
- **Held keys without accent variants do not repeat.** With macOS press-and-hold on (`ApplePressAndHoldEnabled`, the default), holding `j`, `m`, `b`, `x`, `v`, `q` or a digit sends one character instead of a stream. wxOSX passes keys through Cocoa's text input (`interpretKeyEvents`), so held keys go to the press-and-hold input method (InputMethodKit). myterminal runs as an unbundled executable and cannot reach that service reliably (the console logs `error messaging the mach port for IMKCFRunLoopWakeUpReliable`), so the repeats never arrive as `wxEVT_CHAR`. Workaround: launch with `./build/myterminal -ApplePressAndHoldEnabled NO`. Possible fixes: turn the setting off for the app at startup (`CFPreferencesSetAppValue` from C++, or `NSUserDefaults registerDefaults:` from Objective-C++); resend the first press's bytes on `wxEVT_KEY_DOWN` auto-repeats (`wxKeyEvent::IsAutoRepeat()`) so Cocoa never sees them; or package the app as a `.app` bundle.

## Screen model

- **The history is never trimmed.** `LineBuffer` keeps every line for the life of the window. Scrolling back works with the mouse wheel or trackpad only; there is no scrollbar or key binding.
- **The alternate screen is resized by truncating.** Rows and columns that no longer fit are dropped. Full-screen programs redraw on `SIGWINCH`, so this is usually invisible.
- **A cursor row can briefly disappear.** If an erase shortens a line so that the cursor sits on a now-empty wrapped row, moving the cursor away removes that row, and the rows below shift up by one.
- **Character widths come from macOS `wcwidth_l`.** Emoji sequences joined with U+200D (ZWJ), flags, skin-tone modifiers and some newer emoji are measured one code point at a time, so they take more columns than the single glyph drawn, or the program and the terminal disagree on the width.
- **A wide character on a 1-column window is stored narrow**, so it is drawn over its neighbour's space.
- **Only 8 combining marks are kept per cell** (`MAX_COMBINING_MARKS`); further marks are dropped. A mark written right after an erase attaches to the blank cell and is not drawn.

## Escape sequences

- **Reverse index (`ESC M`) on the main screen's top row does nothing.** On the alternate screen it scrolls the region down, which is what `less` needs. On the main screen it would mean pushing the bottom row out of a screen that is laid out from the bottom, so it is left out; elsewhere on the main screen it moves the cursor up one row.
- **The main screen has no scroll region.** `CSI t;b r` only homes the cursor there, and insert/delete lines (`CSI L`/`M`) and scroll up/down (`CSI S`/`T`) do nothing. The alternate screen handles all of them; programs that use them on the main screen (a status line kept by `tmux`-like tools, some REPLs) will draw wrongly.
- **CSI coverage is partial.** Saving and restoring the cursor with `CSI s`/`u` is not handled (`ESC 7`/`ESC 8` are), nor origin mode (`CSI ?6 h`), tab stops, or the cursor style (`CSI n SP q`). They are tokenized correctly but then ignored. See [ansi-handling.md](ansi-handling.md) for what is supported.
- **A huge CSI number throws.** `ParsedAnsi` reads each run of digits with `std::stoi`, which throws `std::out_of_range` for a number that does not fit in an `int`, and nothing catches it.
- **Character sets, the keypad mode and reset are ignored.** `ESC ( 0` (line-drawing characters) is parsed but not applied, so box-drawing shows as plain letters such as `q` and `x`. `ESC =`/`ESC >` and the full reset `ESC c` are ignored. OSC, DCS and the other control strings are dropped whole, so a window title (`ESC ] 0 ; title BEL`) is never shown.
- **Bracketed paste (`CSI ?2004 h`) is ignored.** The terminal has no paste yet, so there is nothing to bracket.

## Panes

- **Pane keys take keys from the shell in tabs.** In a `MultiPane`, Option+:, Option+", Option+arrow (bash's and zsh's word movement in some setups), Ctrl+Option+arrow, Shift+arrow, Option+s and Option+n never reach the program. `--single` windows keep every key.
- **The split keys fall back to US key positions.** Option+: and Option+" are matched on the character when wx reports it, else on the `;` and `'` keys with Shift, which is where `:` and `"` sit on a US layout. Option+s is matched on the key code `'S'`, because Option composes a different character (ß) on macOS.
- **Dragging a divider resizes the shells on every mouse move.** Each `relayout` sets the panes' sizes, and each terminal whose rows or columns change sends `TIOCSWINSZ`, so a full-screen program redraws many times during a drag.
- **A Shift+click is not reported to the program.** It toggles the pane's selection instead, so the program sees the button's release without its press.
- **Sync sends keys, not pastes or mouse events.** Only keystrokes go to the synced panes. Mouse and wheel events go to the pane under the pointer.
- **The layout is not saved.** A tab's splits, ratios, selection and sync are lost when the tab closes; there is no way to move a pane to another tab or swap two panes.

## Mouse

- **No selection or copy.** Clicks and drags are only ever sent to a program that asked for mouse reporting; with reporting off they do nothing. There is also no way to bypass reporting (xterm uses Shift), so text in vim with `mouse=a` cannot be selected.
- **The legacy mouse encoding stops at column and row 223**, where a byte can no longer hold the position; events past it are not sent. Programs that turn on SGR reporting (`CSI ?1006 h`), as vim does, are not affected. UTF-8 (`?1005`) and urxvt (`?1015`) encodings are not supported.

## Colors

- **SGR limits.** The colon form of extended colours (`38:2::r:g:b`) is not parsed, and `ParsedAnsi` drops empty parameters, so `CSI ;31 m` reads as `CSI 31 m`. Bold does not brighten colours 0–7. See [feats/colors.md](feats/colors.md).
- **Background colour on the main screen is partial.** A line brought in by `lineFeed` keeps the default background, and coloured blanks past the text belong to the line, so they reflow with it on resize.

## Shell process

- **Closing a tab leaves the shell's background jobs running.** `Shell::close()` sends `SIGKILL`, so bash cannot run its `SIGHUP` handler: it does not pass `SIGHUP` on to its jobs, and it does not save its history to `~/.bash_history`. A job started with `&` keeps running with no terminal after its tab or window is closed. The foreground job still gets `SIGHUP` from the kernel when the pty is closed. `SIGKILL` is used because a shell that ignores `SIGHUP` (`trap '' HUP`) would otherwise make the blocking `waitpid` freeze the UI. A possible fix: send `SIGHUP`, poll `waitpid(WNOHANG)` for a short grace period, and send `SIGKILL` only if the shell is still alive.
