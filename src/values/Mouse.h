#pragma once

#include <string_view>

/*
	Mouse reporting: which events a program asked for (CSI ? 1000/1002/1003 h)
	and the button codes of the reports sent to it.
*/

enum class MouseTracking { OFF, CLICKS, DRAG, MOTION };

inline constexpr int MOUSE_BUTTON_LEFT = 0;
inline constexpr int MOUSE_BUTTON_MIDDLE = 1;
inline constexpr int MOUSE_BUTTON_RIGHT = 2;
inline constexpr int MOUSE_BUTTON_NONE = 3; // release in the legacy encoding, or motion
inline constexpr int MOUSE_WHEEL_UP = 64;
inline constexpr int MOUSE_WHEEL_DOWN = 65;

inline constexpr int MOUSE_FLAG_SHIFT = 4;
inline constexpr int MOUSE_FLAG_META = 8;
inline constexpr int MOUSE_FLAG_CTRL = 16;
inline constexpr int MOUSE_FLAG_MOTION = 32;

// legacy encoding adds 32 to each value and cannot go past 223
inline constexpr int MOUSE_LEGACY_OFFSET = 32;
inline constexpr int MOUSE_LEGACY_MAX = 223;

inline constexpr std::string_view MOUSE_SGR_PREFIX = "\x1b[<";
inline constexpr std::string_view MOUSE_LEGACY_PREFIX = "\x1b[M";

// a click within this many ms of the previous one counts as a double/triple click
inline constexpr long MULTI_CLICK_MS = 400;
