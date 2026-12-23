#ifndef MYTERMINAL_REPORTS_H
#define MYTERMINAL_REPORTS_H

#include <string_view>

enum class DeviceReport {
	STATUS = 5,
	CURSOR_POSITION = 6
};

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

#endif
