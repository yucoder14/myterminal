#ifndef MYTERMINAL_CONSTANTS_H
#define MYTERMINAL_CONSTANTS_H

#include <string_view>

constexpr std::string_view ARROW_UP = "\033[A";
constexpr std::string_view ARROW_DOWN = "\033[B";
constexpr std::string_view ARROW_RIGHT = "\033[C";
constexpr std::string_view ARROW_LEFT = "\033[D";

constexpr int CONTROL_MASK = 0x1F;

#endif
