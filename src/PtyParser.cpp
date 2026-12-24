#include "PtyParser.h"

#include "Screen.h"
#include "values/Unicode.h"

void PtyParser::feed(std::string_view bytes, Screen &screen) {
	for (char c : bytes) {
		feedByte(static_cast<unsigned char>(c), screen);
	}
}

void PtyParser::feedByte(unsigned char b, Screen &screen) {
	// controls that act the same in every state
	if (b == static_cast<unsigned char>(CANCEL_CHAR) ||
			b == static_cast<unsigned char>(SUBSTITUTE_CHAR)) {
		state = State::GROUND;
		pendingContinuations = 0;
		return;
	}

	switch (state) {
		case State::GROUND:
			ground(b, screen);
			break;
		case State::ESCAPE:
			escape(b, screen);
			break;
		case State::CSI:
		case State::CSI_IGNORE:
			csi(b, screen);
			break;
		case State::OSC:
			if (b == static_cast<unsigned char>(BELL_CHAR)) {
				screen.osc(osc);
				state = State::GROUND;
			} else if (b == static_cast<unsigned char>(ESCAPE_CHAR)) {
				// ESC \ ends the string; the '\' arrives as an ignored escape
				screen.osc(osc);
				enterEscape();
			} else if (b >= 0x20 && osc.size() < MAX_OSC_LENGTH) {
				osc += static_cast<char>(b);
			}
			break;
		case State::STRING_IGNORE:
			if (b == static_cast<unsigned char>(ESCAPE_CHAR)) {
				enterEscape();
			} else if (b == static_cast<unsigned char>(BELL_CHAR)) {
				state = State::GROUND;
			}
			break;
	}
}

void PtyParser::ground(unsigned char b, Screen &screen) {
	if (pendingContinuations > 0) {
		if ((b & 0xC0) == 0x80) {
			codePoint = (codePoint << 6) | (b & 0x3F);
			if (--pendingContinuations == 0) {
				bool invalid = codePoint < minimumForLength || codePoint > MAX_CODE_POINT ||
					(codePoint >= 0xD800 && codePoint <= 0xDFFF);
				screen.print(invalid ? REPLACEMENT_CHAR : codePoint);
			}
			return;
		}
		// sequence cut short: replace it, then handle this byte normally
		pendingContinuations = 0;
		screen.print(REPLACEMENT_CHAR);
	}

	if (b == static_cast<unsigned char>(ESCAPE_CHAR)) {
		enterEscape();
	} else if (b < 0x20) {
		screen.control(static_cast<char>(b));
	} else if (b < 0x7F) {
		screen.print(b);
	} else if (b == 0x7F) {
		// DEL is ignored
	} else if ((b & 0xE0) == 0xC0) {
		codePoint = b & 0x1F;
		pendingContinuations = 1;
		minimumForLength = 0x80;
	} else if ((b & 0xF0) == 0xE0) {
		codePoint = b & 0x0F;
		pendingContinuations = 2;
		minimumForLength = 0x800;
	} else if ((b & 0xF8) == 0xF0) {
		codePoint = b & 0x07;
		pendingContinuations = 3;
		minimumForLength = 0x10000;
	} else {
		screen.print(REPLACEMENT_CHAR);
	}
}

void PtyParser::enterEscape() {
	state = State::ESCAPE;
	intermediates.clear();
}

void PtyParser::enterCsi() {
	state = State::CSI;
	sequence = CsiSequence();
	currentGroup.clear();
	currentValue = MISSING_PARAM;
	sawParam = false;
}

void PtyParser::escape(unsigned char b, Screen &screen) {
	if (b == static_cast<unsigned char>(ESCAPE_CHAR)) {
		enterEscape();
		return;
	}
	if (b < 0x20) {
		screen.control(static_cast<char>(b));
		return;
	}
	if (b >= INTERMEDIATE_FIRST && b <= INTERMEDIATE_LAST) {
		intermediates += static_cast<char>(b);
		return;
	}
	if (intermediates.empty()) {
		switch (static_cast<char>(b)) {
			case CSI_INTRODUCER:
				enterCsi();
				return;
			case OSC_INTRODUCER:
				state = State::OSC;
				osc.clear();
				return;
			case DCS_INTRODUCER:
			case SOS_INTRODUCER:
			case PM_INTRODUCER:
			case APC_INTRODUCER:
				state = State::STRING_IGNORE;
				return;
			default:
				break;
		}
	}
	if (b < 0x7F) {
		screen.escape(intermediates, static_cast<char>(b));
	}
	state = State::GROUND;
}

void PtyParser::finishCsiParam() {
	currentGroup.push_back(currentValue);
	if (sequence.params.size() < MAX_CSI_PARAMS) {
		sequence.params.push_back(currentGroup);
	}
	currentGroup.clear();
	currentValue = MISSING_PARAM;
}

void PtyParser::csi(unsigned char b, Screen &screen) {
	if (b == static_cast<unsigned char>(ESCAPE_CHAR)) {
		enterEscape();
		return;
	}
	if (b < 0x20) {
		// C0 controls are executed in the middle of a sequence
		screen.control(static_cast<char>(b));
		return;
	}
	if (b >= FINAL_FIRST && b <= FINAL_LAST) {
		if (state == State::CSI) {
			if (sawParam) finishCsiParam();
			sequence.final = static_cast<char>(b);
			screen.csi(sequence);
		}
		state = State::GROUND;
		return;
	}
	if (state == State::CSI_IGNORE) return;

	if (b >= INTERMEDIATE_FIRST && b <= INTERMEDIATE_LAST) {
		sequence.intermediates += static_cast<char>(b);
	} else if (!sequence.intermediates.empty()) {
		// a parameter byte after an intermediate byte is malformed
		state = State::CSI_IGNORE;
	} else if (b >= '0' && b <= '9') {
		int digit = b - '0';
		currentValue = currentValue == MISSING_PARAM ? digit : currentValue * 10 + digit;
		if (currentValue > MAX_CSI_PARAM_VALUE) currentValue = MAX_CSI_PARAM_VALUE;
		sawParam = true;
	} else if (b == ';') {
		finishCsiParam();
		sawParam = true;
	} else if (b == ':') {
		currentGroup.push_back(currentValue);
		currentValue = MISSING_PARAM;
		sawParam = true;
	} else if (b >= PARAM_PREFIX_FIRST && b <= PARAM_PREFIX_LAST) {
		if (sawParam || sequence.prefix != 0) {
			state = State::CSI_IGNORE;
		} else {
			sequence.prefix = static_cast<char>(b);
		}
	} else {
		state = State::CSI_IGNORE;
	}
}
