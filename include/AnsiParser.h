#ifndef MYTERMINAL_ANSIPARSER_H
#define MYTERMINAL_ANSIPARSER_H

#include <optional>
#include <string>
#include <vector>

#include "PtyData.h"

class AnsiParser {
public:
	std::optional<PtyData> parse(char b);
	std::vector<PtyData> parse(const std::vector<char> &bytes);

private:
	bool esc = false;
	bool csi = false;
	std::string pending_ansi;
};

#endif
