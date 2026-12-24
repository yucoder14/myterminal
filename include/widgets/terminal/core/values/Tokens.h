#ifndef MYTERMINAL_TOKENS_H
#define MYTERMINAL_TOKENS_H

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
	char32_t keycode = 0;
	std::string ansicode;
};

enum class StringIntroducer : char {
	DEVICE_CONTROL = 'P',
	START_OF_STRING = 'X',
	OPERATING_SYSTEM_COMMAND = ']',
	PRIVACY_MESSAGE = '^',
	APPLICATION_PROGRAM_COMMAND = '_'
};

constexpr char INTERMEDIATE_FIRST = 0x20;
constexpr char INTERMEDIATE_LAST = 0x2F;

constexpr char CSI_PREFIX_FIRST = 0x3C;
constexpr char CSI_PREFIX_LAST = 0x3F;
constexpr char CSI_FINAL_FIRST = 0x40;
constexpr char CSI_FINAL_LAST = 0x7E;

#endif
