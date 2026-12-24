#include "widgets/terminal/core/parsers/ParsedAnsi.h"

#include <algorithm>
#include <regex>

#include "widgets/terminal/core/values/Tokens.h"

ParsedAnsi::ParsedAnsi(const std::string &csi) {
	static const std::regex private_regex("^\\?.+");
	static const std::regex arg_regex("([0-9]+)");

	if (!csi.empty() && csi[0] >= CSI_PREFIX_FIRST && csi[0] <= CSI_PREFIX_LAST) {
		prefix_char = csi[0];
	}
	private_mode = std::regex_match(csi, private_regex);
	intermediate = std::any_of(csi.begin(), csi.end(), [](char c) {
		return c >= INTERMEDIATE_FIRST && c <= INTERMEDIATE_LAST;
	});

	if (!csi.empty()) {
		final_char = csi.back();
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

bool ParsedAnsi::hasPrefix() const {
	return prefix_char != 0;
}

char ParsedAnsi::prefix() const {
	return prefix_char;
}

bool ParsedAnsi::hasIntermediate() const {
	return intermediate;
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
