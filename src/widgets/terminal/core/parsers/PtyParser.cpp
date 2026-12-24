#include "widgets/terminal/core/parsers/PtyParser.h"

#include <optional>
#include <utility>

#include "widgets/terminal/core/values/Tokens.h"
#include "widgets/terminal/core/values/Unicode.h"

bool PtyParser::startsString(char b) {
	switch (static_cast<StringIntroducer>(b)) {
		case StringIntroducer::DEVICE_CONTROL:
		case StringIntroducer::START_OF_STRING:
		case StringIntroducer::OPERATING_SYSTEM_COMMAND:
		case StringIntroducer::PRIVACY_MESSAGE:
		case StringIntroducer::APPLICATION_PROGRAM_COMMAND:
			return true;
		default:
			return false;
	}
}

void PtyParser::emitPrintable(char32_t code_point, std::vector<PtyData> &tokens) {
	PtyData data;
	data.type = PtyDataType::PRINTABLE;
	data.keycode = code_point;
	tokens.push_back(std::move(data));
}

void PtyParser::parseByte(char b, std::vector<PtyData> &tokens) {
	PtyData data;

	if (in_string) {
		if (b == static_cast<char>(ControlChar::BELL)) {
			in_string = false;
			return;
		}
		if (b != static_cast<char>(ControlChar::ESCAPE)) {
			return;
		}
		in_string = false;
	}

	if (!esc && !csi) {
		if (static_cast<unsigned char>(b) > UTF8_ASCII_LAST) {
			std::optional<char32_t> code_point = utf8.decode(b);
			if (code_point) {
				emitPrintable(*code_point, tokens);
			}
			return;
		}
		std::optional<char32_t> broken = utf8.abort();
		if (broken) {
			emitPrintable(*broken, tokens);
		}
	}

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
				} else if (pending_escape.empty() && startsString(b)) {
					in_string = true;
					esc = false;
				} else if (b >= INTERMEDIATE_FIRST && b <= INTERMEDIATE_LAST) {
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
				if (b >= CSI_FINAL_FIRST && b <= CSI_FINAL_LAST) {
					csi = false;
					data.type = PtyDataType::ANSI;
					data.ansicode.swap(pending_ansi);
					pending_ansi.clear();
				}
			} else {
				data.type = PtyDataType::PRINTABLE;
				data.keycode = static_cast<unsigned char>(b);
			}
			break;
	}

	if (esc || csi || in_string) {
		return;
	}
	tokens.push_back(std::move(data));
}

std::vector<PtyData> PtyParser::parse(const std::vector<char> &bytes) {
	std::vector<PtyData> tokens;
	for (char b : bytes) {
		parseByte(b, tokens);
	}
	return tokens;
}
