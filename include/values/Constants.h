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

constexpr std::string_view CSI = "\033[";
constexpr char REPLY_SEPARATOR = ';';
constexpr char CURSOR_REPORT_FINAL = 'R';
constexpr char DEVICE_STATUS_REQUEST = 'n';
constexpr char DEVICE_ATTRIBUTES_REQUEST = 'c';
constexpr char SECONDARY_ATTRIBUTES_PREFIX = '>';
constexpr std::string_view STATUS_OK_REPLY = "\033[0n";
constexpr std::string_view PRIMARY_ATTRIBUTES_REPLY = "\033[?1;2c";
constexpr std::string_view SECONDARY_ATTRIBUTES_REPLY = "\033[>0;10;0c";

constexpr std::string_view FOCUS_IN = "\033[I";
constexpr std::string_view FOCUS_OUT = "\033[O";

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

constexpr std::string_view TERM_TYPE = "xterm-256color";

constexpr int CONTROL_MASK = 0x1F;

constexpr char INTERMEDIATE_FIRST = 0x20;
constexpr char INTERMEDIATE_LAST = 0x2F;

constexpr char CSI_PREFIX_FIRST = 0x3C;
constexpr char CSI_PREFIX_LAST = 0x3F;
constexpr char CSI_FINAL_FIRST = 0x40;
constexpr char CSI_FINAL_LAST = 0x7E;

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
