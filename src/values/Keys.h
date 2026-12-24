#pragma once

#include <string_view>
#include <vector>

/*
	What the terminal sends to the program for keys that are not plain text.
*/

inline constexpr std::string_view KEY_ENTER = "\r";
inline constexpr std::string_view KEY_BACKSPACE = "\x7f";
inline constexpr std::string_view KEY_TAB = "\t";
inline constexpr std::string_view KEY_BACKTAB = "\x1b[Z";
inline constexpr std::string_view KEY_ESCAPE = "\x1b";
inline constexpr std::string_view CSI_PREFIX = "\x1b[";
inline constexpr std::string_view SS3_PREFIX = "\x1bO";

// final byte of the cursor/home/end keys: CSI x, SS3 x or CSI 1;mod x
inline constexpr char FINAL_UP = 'A';
inline constexpr char FINAL_DOWN = 'B';
inline constexpr char FINAL_RIGHT = 'C';
inline constexpr char FINAL_LEFT = 'D';
inline constexpr char FINAL_END = 'F';
inline constexpr char FINAL_HOME = 'H';

// keys sent as CSI n ~ (or CSI n;mod ~)
inline constexpr int TILDE_INSERT = 2;
inline constexpr int TILDE_DELETE = 3;
inline constexpr int TILDE_PAGE_UP = 5;
inline constexpr int TILDE_PAGE_DOWN = 6;

// F1-F4 are SS3 P..S; F5-F12 are CSI n ~ with these numbers
inline constexpr std::string_view F1_TO_F4_FINALS = "PQRS";
inline const std::vector<int> FUNCTION_TILDE_CODES = {15, 17, 18, 19, 20, 21, 23, 24};

// xterm modifier parameter: 1 + shift(1) + alt(2) + ctrl(4)
inline constexpr int MODIFIER_SHIFT = 1;
inline constexpr int MODIFIER_ALT = 2;
inline constexpr int MODIFIER_CTRL = 4;

inline constexpr std::string_view FOCUS_IN = "\x1b[I";
inline constexpr std::string_view FOCUS_OUT = "\x1b[O";
inline constexpr std::string_view PASTE_START = "\x1b[200~";
inline constexpr std::string_view PASTE_END = "\x1b[201~";

// lines scrolled per mouse wheel notch
inline constexpr int WHEEL_LINES = 3;

/*
	The control character Ctrl+key produces, or -1 if the key has none:
	Ctrl+A..Z are 1..26, Ctrl+@/Space is NUL, Ctrl+[ \ ] ^ _ are 27..31,
	Ctrl+? is DEL. Digits follow the xterm convention (Ctrl+2 = NUL ... Ctrl+8 = DEL).
*/
inline int controlCode(int key) {
	if (key >= 'A' && key <= 'Z') return key - 'A' + 1;
	if (key >= 'a' && key <= 'z') return key - 'a' + 1;
	switch (key) {
		case '@': case ' ': case '2': return 0x00;
		case '[': case '3': return 0x1B;
		case '\\': case '4': return 0x1C;
		case ']': case '5': return 0x1D;
		case '^': case '6': return 0x1E;
		case '_': case '-': case '/': case '7': return 0x1F;
		case '?': case '8': return 0x7F;
		default: return -1;
	}
}
