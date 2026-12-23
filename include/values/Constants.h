#ifndef MYTERMINAL_CONSTANTS_H
#define MYTERMINAL_CONSTANTS_H

#include <string_view>

constexpr std::string_view ARROW_UP = "\033[A";
constexpr std::string_view ARROW_DOWN = "\033[B";
constexpr std::string_view ARROW_RIGHT = "\033[C";
constexpr std::string_view ARROW_LEFT = "\033[D";

constexpr std::string_view APP_ARROW_UP = "\033OA";
constexpr std::string_view APP_ARROW_DOWN = "\033OB";
constexpr std::string_view APP_ARROW_RIGHT = "\033OC";
constexpr std::string_view APP_ARROW_LEFT = "\033OD";

constexpr std::string_view TERM_TYPE = "xterm-256color";

constexpr int CONTROL_MASK = 0x1F;

constexpr char ESC_INTERMEDIATE_FIRST = 0x20;
constexpr char ESC_INTERMEDIATE_LAST = 0x2F;

#endif
