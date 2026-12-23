#include "AnsiParser.h"

#include <cctype>

std::optional<PtyData> AnsiParser::parse(char b) {
	PtyData data;

	switch (b) {
		case BELL_CHAR:
			data.type = PtyDataType::BELL;
			break;
		case BACKSPACE_CHAR:
			data.type = PtyDataType::BACKSPACE;
			break;
		case TAB_CHAR:
			data.type = PtyDataType::TAB;
			break;
		case NEWLINE_CHAR:
			data.type = PtyDataType::NEWLINE;
			break;
		case CARRIAGE_CHAR:
			data.type = PtyDataType::CARRIAGE;
			break;
		case ESCAPE_CHAR:
			esc = true;
			break;
		default:
			if (esc) {
				if (b == '[') {
					csi = true;
					esc = false;
				} else {
					esc = false;
					data.type = PtyDataType::ESCAPE;
					data.ansicode.push_back(b);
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

std::vector<PtyData> AnsiParser::parse(const std::vector<char> &bytes) {
	std::vector<PtyData> tokens;
	for (char b : bytes) {
		std::optional<PtyData> token = parse(b);
		if (token) {
			tokens.push_back(std::move(*token));
		}
	}
	return tokens;
}
