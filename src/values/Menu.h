#pragma once

#include <wx/defs.h>

/*
	Menu command ids shared by the menu bar (MainFrame) and the pane's
	context menu (TerminalPane), plus the keys of the Option shortcuts.
*/

enum MenuId : int {
	ID_NEW_WINDOW = wxID_HIGHEST + 1,
	ID_NEW_TAB,
	ID_CLOSE_PANE,
	ID_CLOSE_TAB,
	ID_SPLIT_HORIZONTAL,
	ID_SPLIT_VERTICAL,
	ID_TOGGLE_SYNC,
	ID_NEXT_TAB,
	ID_PREVIOUS_TAB,
	ID_CLEAR_SCROLLBACK,
};

// Option+" and Option+: are Option+Shift+' and Option+Shift+; on a US keyboard
inline constexpr int KEY_SPLIT_HORIZONTAL = '"';
inline constexpr int KEY_SPLIT_HORIZONTAL_UNSHIFTED = '\'';
inline constexpr int KEY_SPLIT_VERTICAL = ':';
inline constexpr int KEY_SPLIT_VERTICAL_UNSHIFTED = ';';
inline constexpr int KEY_SYNC = 'S';

// macOS virtual key codes for the same keys, in case the key code is translated
inline constexpr int MAC_KEY_QUOTE = 0x27;
inline constexpr int MAC_KEY_SEMICOLON = 0x29;
inline constexpr int MAC_KEY_S = 0x01;
