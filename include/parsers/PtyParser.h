#ifndef MYTERMINAL_PTYPARSER_H
#define MYTERMINAL_PTYPARSER_H

#include <optional>
#include <string>
#include <vector>

#include "values/PtyData.h"

class PtyParser {
public:
	std::optional<PtyData> parse(char b);
	std::vector<PtyData> parse(const std::vector<char> &bytes);

private:
	bool esc = false;
	bool csi = false;
	std::string pending_ansi;
	std::string pending_escape;
};

#endif
