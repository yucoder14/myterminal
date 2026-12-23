#ifndef MYTERMINAL_ANSI_H
#define MYTERMINAL_ANSI_H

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
