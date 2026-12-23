#ifndef MYTERMINAL_PARSEDANSI_H
#define MYTERMINAL_PARSEDANSI_H

#include <string>
#include <vector>

struct ParsedAnsi {
	bool set_mode = false;
	bool private_mode = false;
	char mode;
	std::vector<int> args;
};

ParsedAnsi parseAnsiString(std::string str);

#endif
