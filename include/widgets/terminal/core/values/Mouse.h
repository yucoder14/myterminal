#ifndef MYTERMINAL_MOUSE_H
#define MYTERMINAL_MOUSE_H

#include <string_view>

enum class MouseButton {
	LEFT = 0,
	MIDDLE = 1,
	RIGHT = 2,
	RELEASE = 3,
	WHEEL_UP = 64,
	WHEEL_DOWN = 65
};

enum class MouseTracking {
	OFF,
	PRESS,
	DRAG,
	MOTION
};

struct MousePointer {
	int row = 0;
	int col = 0;
	bool shift = false;
	bool alt = false;
	bool control = false;
};

constexpr std::string_view MOUSE_SGR_PREFIX = "\033[<";
constexpr std::string_view MOUSE_LEGACY_PREFIX = "\033[M";
constexpr char MOUSE_SGR_PRESS = 'M';
constexpr char MOUSE_SGR_RELEASE = 'm';
constexpr int MOUSE_SHIFT = 4;
constexpr int MOUSE_ALT = 8;
constexpr int MOUSE_CONTROL = 16;
constexpr int MOUSE_MOTION_FLAG = 32;
constexpr int MOUSE_LEGACY_OFFSET = 32;
constexpr int MOUSE_LEGACY_LAST = 223;

#endif
