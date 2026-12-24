#ifndef MYTERMINAL_PTYPARSER_H
#define MYTERMINAL_PTYPARSER_H

#include <string>
#include <vector>

#include "widgets/terminal/core/parsers/Utf8Codec.h"
#include "widgets/terminal/core/values/Tokens.h"

class PtyParser {
public:
	std::vector<PtyData> parse(const std::vector<char> &bytes);

private:
	static bool startsString(char b);
	void parseByte(char b, std::vector<PtyData> &tokens);
	void emitPrintable(char32_t code_point, std::vector<PtyData> &tokens);

	bool esc = false;
	bool in_string = false;
	bool csi = false;
	std::string pending_ansi;
	std::string pending_escape;
	Utf8Codec utf8;
};

#endif
