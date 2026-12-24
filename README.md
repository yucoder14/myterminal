# myterminal

A terminal emulator in C++ and wxWidgets with tabs, split panes and pane
synchronization. It emulates enough of xterm (`TERM=xterm-256color`) to run
vim, less, htop and Claude Code.

## Build

Prerequisites: wxWidgets 3.x (`brew install wxwidgets`), CMake, a C++17 compiler.

```sh
cmake -S . -B build
cmake --build build -j
./build/myterminal
```

Tests:

```sh
(cd build && ctest)   # parser, screen model and pane layout
./build/gui_smoke     # opens a window and drives it with synthesized events
```

## Keys and mouse

| Action | Shortcut |
|---|---|
| Split the pane horizontally (one above the other) | Option+" |
| Split the pane vertically (side by side) | Option+: |
| Move to the pane left/right/above/below | Option+arrow |
| Select panes (adds the current pane and the next one) | Shift+arrow |
| Select or deselect a pane with the mouse | Command+click |
| Sync the selected panes, or all panes if none are selected; with nothing selected and sync on, turn sync off | Option+S |
| New tab / new window | Command+T / Command+N |
| Close pane / close tab | Command+W / Command+Shift+W |
| Next / previous tab, go to tab n | Command+Shift+] / [, Command+1..9 |
| Copy / paste / clear scrollback | Command+C / Command+V / Command+K |
| Scroll back a page | Shift+PageUp / Shift+PageDown |

- Text typed into a synced pane goes to every pane in its sync group. Synced
  panes have an orange frame and the tab title starts with ⇄. Selected panes
  have a blue frame, and the focused pane has a gray one.
- Click a pane to focus it. Drag a divider to resize panes.
- Drag to select text. Double-click selects a word, triple-click a line.
  Right-click opens a menu with copy, paste, split, sync and close.
- The wheel scrolls back through history. In full-screen programs it sends
  arrow keys instead.
- When a program turns on mouse reporting (vim with `mouse=a`, Claude Code,
  htop), clicks, drags and the wheel are sent to it. Hold Shift to select
  text instead.
- Option acts as Meta: Option+key sends ESC followed by the key.
- If an Option or Shift arrow has no pane in that direction, the key goes to
  the program.

## Layout

- `src/PtyParser`: VT500-style state machine. It decodes UTF-8 and splits the
  stream into printable text, controls, CSI, ESC and OSC sequences.
- `src/Screen`: the terminal model. Primary and alternate buffers, scrollback,
  scroll regions, SGR (16/256/truecolor), DEC modes, mouse modes, bracketed
  paste, focus events, synchronized output, and replies to device queries.
- `src/Shell`: the child process on a pseudo terminal.
- `src/SplitTree`: the pane layout of one tab (no wxWidgets).
- `src/TerminalPane`, `src/TabPage`, `src/MainFrame`: the widgets.
- `src/values/`: constants and small value types, grouped by topic.

# Useful Readings
https://tldp.org/HOWTO/Text-Terminal-HOWTO-7.html#ss7.2
https://poor.dev/blog/terminal-anatomy/
https://en.wikibooks.org/wiki/Serial_Programming/termios#Introduction
https://invisible-island.net/xterm/ctlseqs/ctlseqs.html
https://vt100.net/emu/dec_ansi_parser
