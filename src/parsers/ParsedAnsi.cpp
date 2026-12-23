#include "parsers/ParsedAnsi.h"

#include <algorithm>
#include <regex>

ParsedAnsi::ParsedAnsi(const std::string &csi) {
	static const std::regex set_regex("^(=).+");
	static const std::regex private_regex("^\\?.+");
	static const std::regex mode_regex("[a-zA-Z]$");
	static const std::regex arg_regex("([0-9]+)");

	set_mode = std::regex_match(csi, set_regex);
	private_mode = std::regex_match(csi, private_regex);

	std::smatch mode_match;
	if (std::regex_search(csi, mode_match, mode_regex)) {
		final_char = mode_match.str(0)[0];
	}

	std::smatch arg_match;
	std::string::const_iterator search_start(csi.cbegin());
	while (std::regex_search(search_start, csi.cend(), arg_match, arg_regex)) {
		params.push_back(std::stoi(arg_match.str(0)));
		search_start = arg_match.suffix().first;
	}
}

char ParsedAnsi::mode() const {
	return final_char;
}

bool ParsedAnsi::isPrivate() const {
	return private_mode;
}

bool ParsedAnsi::isSet() const {
	return set_mode;
}

const std::vector<int> &ParsedAnsi::args() const {
	return params;
}

int ParsedAnsi::arg(std::size_t index, int fallback) const {
	return index < params.size() ? params[index] : fallback;
}

int ParsedAnsi::count() const {
	return std::max(1, arg(0, 1));
}

int ParsedAnsi::position(std::size_t index) const {
	return std::max(1, arg(index, 1)) - 1;
}
