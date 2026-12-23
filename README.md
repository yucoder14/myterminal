# Goals
- [x] figure out how to create a gui application with c++; using wxWidgets
- [x] spawn a shell; using forkpty, ~~select, fd_set, and fds~~ ended up using fcntl
- [x] figure out how to send/display keystrokes with wxWidgets
- [x] have a basic framework before I go crazy
- [x] Correctly send typed keys, and signals (right now it crashes when I do Ctrl-C)
- [x] Scrolling 
- [x] Resizing Window; the main screen reflows its lines to the new width
- [ ] Render Man page correctly
- [x] handle arrow keys correctly
- [x] figure out how to parse; a state-machine tokenizer plus a table of CSI handlers
- [x] Set up CMake just for kicks
- [ ] Resizing text size
- [x] Scroll back through history with the mouse wheel / trackpad
- [x] Cursor
- [x] Handle Unicode Characters: UTF-8 decoding, two-column wide characters, combining marks, UTF-8 input
- [x] Colors (16, 256 and RGB) and highlights (bold, dim, italic, underline, inverse, hidden, strikethrough)
- [x] Run vim properly; scroll regions, insert/delete lines and characters, cursor position and terminal replies, mouse (SGR and legacy) and focus reporting

# Useful Readings
https://tldp.org/HOWTO/Text-Terminal-HOWTO-7.html#ss7.2
https://poor.dev/blog/terminal-anatomy/
https://en.wikibooks.org/wiki/Serial_Programming/termios#Introduction

# Prerequisites 
wxWidgets (brew install wxWidgets)
c++

# To compile 
```
cmake -B build
cmake --build build
./build/myterminal
```
