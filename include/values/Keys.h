#ifndef MYTERMINAL_KEYS_H
#define MYTERMINAL_KEYS_H

#include <string_view>

enum class Arrow {
	UP,
	DOWN,
	RIGHT,
	LEFT
};

constexpr std::string_view ARROW_UP = "\033[A";
constexpr std::string_view ARROW_DOWN = "\033[B";
constexpr std::string_view ARROW_RIGHT = "\033[C";
constexpr std::string_view ARROW_LEFT = "\033[D";

constexpr std::string_view APP_ARROW_UP = "\033OA";
constexpr std::string_view APP_ARROW_DOWN = "\033OB";
constexpr std::string_view APP_ARROW_RIGHT = "\033OC";
constexpr std::string_view APP_ARROW_LEFT = "\033OD";

constexpr int CONTROL_MASK = 0x1F;

#endif
