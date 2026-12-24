#pragma once

#include <string_view>

/*
	Replies the terminal writes back to the pty when a program asks.
*/

inline constexpr std::string_view STATUS_OK_REPLY = "\x1b[0n";
// VT220-class with ANSI colour (22)
inline constexpr std::string_view PRIMARY_ATTRIBUTES_REPLY = "\x1b[?62;22c";
inline constexpr std::string_view SECONDARY_ATTRIBUTES_REPLY = "\x1b[>1;10;0c";

inline constexpr int DSR_STATUS = 5;
inline constexpr int DSR_CURSOR_POSITION = 6;
inline constexpr int WINDOW_REPORT_TEXT_SIZE = 18;

inline constexpr int OSC_ICON_AND_TITLE = 0;
inline constexpr int OSC_TITLE = 2;
inline constexpr int OSC_FOREGROUND = 10;
inline constexpr int OSC_BACKGROUND = 11;
inline constexpr std::string_view OSC_QUERY = "?";
