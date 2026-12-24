#pragma once

#include <string_view>

/*
	Final bytes of the escape and CSI sequences the Screen understands.
*/

// ESC <final> (no intermediate byte)
enum class EscapeCommand : char {
	SAVE_CURSOR = '7',
	RESTORE_CURSOR = '8',
	INDEX = 'D',
	NEXT_LINE = 'E',
	TAB_SET = 'H',
	REVERSE_INDEX = 'M',
	FULL_RESET = 'c',
	KEYPAD_APPLICATION = '=',
	KEYPAD_NUMERIC = '>',
};

// ESC ( <final> / ESC ) <final>: character set designation for G0 / G1
inline constexpr char DESIGNATE_G0 = '(';
inline constexpr char DESIGNATE_G1 = ')';
inline constexpr char CHARSET_DEC_GRAPHICS = '0';
// ESC # 8: fill the screen with 'E'
inline constexpr char DEC_LINE_INTERMEDIATE = '#';
inline constexpr char DEC_ALIGNMENT_TEST = '8';
inline constexpr char32_t ALIGNMENT_FILL = U'E';

// CSI <params> <final> with no prefix and no intermediate byte
enum class CsiCommand : char {
	INSERT_CHARS = '@',
	CURSOR_UP = 'A',
	CURSOR_DOWN = 'B',
	CURSOR_FORWARD = 'C',
	CURSOR_BACK = 'D',
	NEXT_LINE = 'E',
	PREVIOUS_LINE = 'F',
	COLUMN_ABSOLUTE = 'G',
	CURSOR_POSITION = 'H',
	TAB_FORWARD = 'I',
	ERASE_DISPLAY = 'J',
	ERASE_LINE = 'K',
	INSERT_LINES = 'L',
	DELETE_LINES = 'M',
	DELETE_CHARS = 'P',
	SCROLL_UP = 'S',
	SCROLL_DOWN = 'T',
	ERASE_CHARS = 'X',
	TAB_BACK = 'Z',
	COLUMN_ABSOLUTE_ALT = '`',
	COLUMN_RELATIVE = 'a',
	REPEAT_CHAR = 'b',
	DEVICE_ATTRIBUTES = 'c',
	ROW_ABSOLUTE = 'd',
	ROW_RELATIVE = 'e',
	CURSOR_POSITION_ALT = 'f',
	TAB_CLEAR = 'g',
	SET_MODE = 'h',
	RESET_MODE = 'l',
	SELECT_GRAPHIC_RENDITION = 'm',
	DEVICE_STATUS = 'n',
	SET_MARGINS = 'r',
	SAVE_CURSOR = 's',
	WINDOW_OPS = 't',
	RESTORE_CURSOR = 'u',
};

inline constexpr char PREFIX_PRIVATE = '?';
inline constexpr char PREFIX_GREATER = '>';
inline constexpr char FINAL_XTVERSION = 'q';
inline constexpr char FINAL_SET_CURSOR_STYLE = 'q';   // with intermediate ' '
inline constexpr char FINAL_SOFT_RESET = 'p';         // with intermediate '!'
inline constexpr char FINAL_REQUEST_MODE = 'p';       // with intermediate '$'
inline constexpr std::string_view CURSOR_STYLE_INTERMEDIATE = " ";
inline constexpr std::string_view SOFT_RESET_INTERMEDIATE = "!";
inline constexpr std::string_view REQUEST_MODE_INTERMEDIATE = "$";

// CSI n J / CSI n K: which part to erase
enum class EraseMode : int { TO_END = 0, TO_START = 1, ALL = 2, SCROLLBACK = 3 };

// CSI n SP q: 0-2 block, 3-4 underline, 5-6 bar (odd numbers blink)
inline constexpr int CURSOR_STYLE_UNDERLINE_FIRST = 3;
inline constexpr int CURSOR_STYLE_BAR_FIRST = 5;

inline constexpr int TAB_WIDTH = 8;
inline constexpr int TAB_CLEAR_CURRENT = 0;
inline constexpr int TAB_CLEAR_ALL = 3;

// SGR (CSI ... m) parameters
enum class Sgr : int {
	RESET = 0,
	BOLD = 1,
	DIM = 2,
	ITALIC = 3,
	UNDERLINE = 4,
	SLOW_BLINK = 5,
	RAPID_BLINK = 6,
	INVERSE = 7,
	HIDDEN = 8,
	STRIKE = 9,
	DOUBLE_UNDERLINE = 21,
	NORMAL_INTENSITY = 22,
	NO_ITALIC = 23,
	NO_UNDERLINE = 24,
	NO_BLINK = 25,
	NO_INVERSE = 27,
	NO_HIDDEN = 28,
	NO_STRIKE = 29,
	EXTENDED_FOREGROUND = 38,
	DEFAULT_FOREGROUND = 39,
	EXTENDED_BACKGROUND = 48,
	DEFAULT_BACKGROUND = 49,
	EXTENDED_UNDERLINE = 58,
};

// first of each run of eight colour parameters (30-37, 40-47, 90-97, 100-107)
inline constexpr int SGR_COLOR_RUN = 8;
inline constexpr int SGR_FOREGROUND_FIRST = 30;
inline constexpr int SGR_BACKGROUND_FIRST = 40;
inline constexpr int SGR_BRIGHT_FOREGROUND_FIRST = 90;
inline constexpr int SGR_BRIGHT_BACKGROUND_FIRST = 100;

// sub-modes of the extended colour parameters: 38;5;n and 38;2;r;g;b
inline constexpr int SGR_COLOR_INDEXED = 5;
inline constexpr int SGR_COLOR_RGB = 2;
