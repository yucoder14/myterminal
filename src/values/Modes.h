#pragma once

/*
	Terminal modes: DEC private modes (CSI ? n h / l), ANSI modes
	(CSI n h / l) and cursor shapes (CSI n SP q).
*/

enum class PrivateMode : int {
	APP_CURSOR_KEYS = 1,
	ORIGIN = 6,
	AUTOWRAP = 7,
	CURSOR_BLINK = 12,
	CURSOR_VISIBLE = 25,
	ALT_SCREEN = 47,
	MOUSE_X10 = 9,
	MOUSE_CLICKS = 1000,
	MOUSE_DRAG = 1002,
	MOUSE_MOTION = 1003,
	FOCUS_EVENTS = 1004,
	MOUSE_UTF8 = 1005,
	MOUSE_SGR = 1006,
	ALT_SCROLL = 1007,
	ALT_SCREEN_CLEAR = 1047,
	SAVE_CURSOR = 1048,
	ALT_SCREEN_SAVE_CURSOR = 1049,
	BRACKETED_PASTE = 2004,
	SYNCHRONIZED_OUTPUT = 2026,
};

inline constexpr int ANSI_INSERT_MODE = 4;
inline constexpr int ANSI_NEWLINE_MODE = 20;

enum class CursorShape { BLOCK, UNDERLINE, BAR };

// DECRQM answers: CSI ? mode ; value $ y
inline constexpr int MODE_NOT_RECOGNIZED = 0;
inline constexpr int MODE_SET = 1;
inline constexpr int MODE_RESET = 2;
