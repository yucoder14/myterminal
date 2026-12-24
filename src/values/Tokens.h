#pragma once

#include <string>
#include <vector>

/*
	Byte values the parser recognizes, and the parsed form of a CSI sequence.
*/

inline constexpr char NUL_CHAR = 0x00;
inline constexpr char BELL_CHAR = 0x07;
inline constexpr char BACKSPACE_CHAR = 0x08;
inline constexpr char TAB_CHAR = 0x09;
inline constexpr char NEWLINE_CHAR = 0x0A;
inline constexpr char VTAB_CHAR = 0x0B;
inline constexpr char FORMFEED_CHAR = 0x0C;
inline constexpr char CARRIAGE_CHAR = 0x0D;
inline constexpr char SHIFT_OUT_CHAR = 0x0E;
inline constexpr char SHIFT_IN_CHAR = 0x0F;
inline constexpr char CANCEL_CHAR = 0x18;
inline constexpr char SUBSTITUTE_CHAR = 0x1A;
inline constexpr char ESCAPE_CHAR = 0x1B;
inline constexpr char DELETE_CHAR = 0x7F;

inline constexpr char CSI_INTRODUCER = '[';
inline constexpr char OSC_INTRODUCER = ']';
inline constexpr char DCS_INTRODUCER = 'P';
inline constexpr char SOS_INTRODUCER = 'X';
inline constexpr char PM_INTRODUCER = '^';
inline constexpr char APC_INTRODUCER = '_';
inline constexpr char STRING_TERMINATOR = '\\';

inline constexpr unsigned char INTERMEDIATE_FIRST = 0x20;
inline constexpr unsigned char INTERMEDIATE_LAST = 0x2F;
inline constexpr unsigned char PARAM_PREFIX_FIRST = 0x3C; // '<' '=' '>' '?'
inline constexpr unsigned char PARAM_PREFIX_LAST = 0x3F;
inline constexpr unsigned char FINAL_FIRST = 0x40;
inline constexpr unsigned char FINAL_LAST = 0x7E;

// longest OSC string kept; longer ones are cut (their content is not needed)
inline constexpr size_t MAX_OSC_LENGTH = 4096;
inline constexpr size_t MAX_CSI_PARAMS = 32;
inline constexpr int MAX_CSI_PARAM_VALUE = 65535;
inline constexpr int MISSING_PARAM = -1;

/*
	CSI <prefix> <params> <intermediates> <final>

	params holds one group per ';'-separated parameter; ':' sub-parameters
	(as in SGR 38:2::r:g:b) stay in the same group. A missing number is
	MISSING_PARAM.
*/
struct CsiSequence {
	char prefix = 0;
	std::vector<std::vector<int>> params;
	std::string intermediates;
	char final = 0;

	// parameter at index, or fallback when missing
	int arg(size_t index, int fallback) const {
		if (index >= params.size() || params[index].empty()) return fallback;
		int v = params[index][0];
		return v == MISSING_PARAM ? fallback : v;
	}
	// parameter as a count: missing or 0 means 1
	int count(size_t index = 0) const {
		int v = arg(index, 1);
		return v == 0 ? 1 : v;
	}
};
