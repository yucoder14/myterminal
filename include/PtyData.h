#ifndef MYTERMINAL_PTYDATA_H
#define MYTERMINAL_PTYDATA_H

#include <vector>

constexpr char BELL_CHAR = 7;
constexpr char BACKSPACE_CHAR = 8;
constexpr char TAB_CHAR = 9;
constexpr char NEWLINE_CHAR = 10;
constexpr char CARRIAGE_CHAR = 13;
constexpr char ESCAPE_CHAR = 27;

enum class PtyDataType {
	PRINTABLE,
	BACKSPACE,
	TAB,
	BELL,
	CARRIAGE,
	NEWLINE,
	ESCAPE,
	ANSI
};

struct PtyData {
	PtyDataType type;
	char keycode;
	std::vector<char> ansicode;
};

void getPtyData(PtyData &data, char b, std::vector<char> &tmp, bool &esc, bool &csi);

#endif
