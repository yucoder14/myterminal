#pragma once

#include <string>
#include <string_view>

#include "values/Tokens.h"

class Screen;

/*
	PtyParser turns the byte stream from the pty into calls on a Screen:
	printable characters (decoded from UTF-8), C0 controls, CSI sequences,
	other escape sequences and OSC strings. DCS, SOS, PM and APC strings are
	consumed and dropped.

	All state lives in the object, so a sequence split across two reads is
	still recognized.
*/
class PtyParser {
public:
	void feed(std::string_view bytes, Screen &screen);

private:
	enum class State { GROUND, ESCAPE, CSI, CSI_IGNORE, OSC, STRING_IGNORE };

	void feedByte(unsigned char b, Screen &screen);
	void ground(unsigned char b, Screen &screen);
	void escape(unsigned char b, Screen &screen);
	void csi(unsigned char b, Screen &screen);
	void enterEscape();
	void enterCsi();
	void finishCsiParam();

	State state = State::GROUND;

	// UTF-8 decoder
	char32_t codePoint = 0;
	int pendingContinuations = 0;
	char32_t minimumForLength = 0;

	// escape and CSI collection
	std::string intermediates;
	CsiSequence sequence;
	std::vector<int> currentGroup;
	int currentValue = MISSING_PARAM;
	bool sawParam = false;

	// OSC collection
	std::string osc;
};
