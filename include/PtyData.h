#ifndef MYTERMINAL_PTYDATA_H
#define MYTERMINAL_PTYDATA_H

#include <string>

enum class ControlChar : char {
	BELL = 7,
	BACKSPACE = 8,
	TAB = 9,
	NEWLINE = 10,
	CARRIAGE = 13,
	ESCAPE = 27
};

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
	std::string ansicode;
};

#endif
