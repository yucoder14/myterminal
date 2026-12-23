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

constexpr int FOREGROUND_FIRST = 30;
constexpr int BACKGROUND_FIRST = 40;
constexpr int BRIGHT_FOREGROUND_FIRST = 90;
constexpr int BRIGHT_BACKGROUND_FIRST = 100;
constexpr int BASIC_COLOR_COUNT = 8;

constexpr int COLOR_CUBE_FIRST = 16;
constexpr int COLOR_CUBE_SIDE = 6;
constexpr int GRAYSCALE_FIRST = 232;
constexpr int GRAYSCALE_BASE = 8;
constexpr int GRAYSCALE_STEP = 10;
constexpr int COLOR_CUBE_BASE = 55;
constexpr int COLOR_CUBE_STEP = 40;

#endif
