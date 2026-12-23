#include "ParsedAnsi.h"

#include <regex>

ParsedAnsi parseAnsiString(std::string str) { 
	ParsedAnsi res;
	std::regex set_regex("^(=).+");
	std::regex private_regex("^\\?.+");
	std::regex mode_regex("[a-zA-Z]$");
	std::regex arg_regex("([0-9]+)"); 

	if (std::regex_match(str, set_regex)) {
		res.set_mode = true;
	}	
	if (std::regex_match(str, private_regex)) {
		res.private_mode = true;
	}	

	std::smatch mode; 
	std::regex_search(str, mode, mode_regex);
	res.mode = std::string(mode[0])[0];

	std::smatch args;
	std::string::const_iterator search_start (str.cbegin());
	while (std::regex_search(search_start, str.cend(), args, arg_regex)) {
		res.args.push_back(std::stoi(std::string(args[0])));
		search_start = args.suffix().first;
	}	

	return res;
}	
