#include "parsers/PtyParser.h"

#include <cctype>

#include "values/Constants.h"

std::optional<PtyData> PtyParser::parse(char b) {
	PtyData data;

	switch (static_cast<ControlChar>(b)) {
		case ControlChar::BELL:
			data.type = PtyDataType::BELL;
			break;
		case ControlChar::BACKSPACE:
			data.type = PtyDataType::BACKSPACE;
			break;
		case ControlChar::TAB:
			data.type = PtyDataType::TAB;
			break;
		case ControlChar::NEWLINE:
			data.type = PtyDataType::NEWLINE;
			break;
		case ControlChar::CARRIAGE:
			data.type = PtyDataType::CARRIAGE;
			break;
		case ControlChar::ESCAPE:
			esc = true;
			pending_escape.clear();
			break;
		default:
			if (esc) {
				if (b == '[' && pending_escape.empty()) {
					csi = true;
					esc = false;
				} else if (b >= ESC_INTERMEDIATE_FIRST && b <= ESC_INTERMEDIATE_LAST) {
					pending_escape.push_back(b);
				} else {
					esc = false;
					data.type = PtyDataType::ESCAPE;
					pending_escape.push_back(b);
					data.ansicode.swap(pending_escape);
					pending_escape.clear();
				}
			} else if (csi) {
				pending_ansi.push_back(b);
				if (std::isalpha(static_cast<unsigned char>(b)) || b == '@') {
					csi = false;
					data.type = PtyDataType::ANSI;
					data.ansicode.swap(pending_ansi);
					pending_ansi.clear();
				}
			} else {
				data.type = PtyDataType::PRINTABLE;
				data.keycode = b;
			}
			break;
	}

	if (esc || csi) {
		return std::nullopt;
	}
	return data;
}

std::vector<PtyData> PtyParser::parse(const std::vector<char> &bytes) {
	std::vector<PtyData> tokens;
	for (char b : bytes) {
		std::optional<PtyData> token = parse(b);
		if (token) {
			tokens.push_back(std::move(*token));
		}
	}
	return tokens;
}
