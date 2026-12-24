#include "widgets/terminal/core/parsers/Utf8Codec.h"

#include <cwchar>
#include <xlocale.h>

#include "widgets/terminal/core/values/Unicode.h"

std::optional<char32_t> Utf8Codec::decode(char byte) {
	unsigned char value = static_cast<unsigned char>(byte);
	bool continuation = (value & UTF8_CONTINUATION_MASK) == UTF8_CONTINUATION_TAG;

	if (remaining == 0) {
		return continuation ? std::optional<char32_t>(REPLACEMENT_CHARACTER) : start(value);
	}
	if (!continuation) {
		start(value);
		return REPLACEMENT_CHARACTER;
	}

	code = (code << UTF8_BITS_PER_CONTINUATION) | (value & UTF8_CONTINUATION_BITS);
	remaining--;
	if (remaining > 0) {
		return std::nullopt;
	}
	if (code < smallest || code > MAX_CODE_POINT || (code >= SURROGATE_FIRST && code <= SURROGATE_LAST)) {
		return REPLACEMENT_CHARACTER;
	}
	return code;
}

std::optional<char32_t> Utf8Codec::abort() {
	if (remaining == 0) {
		return std::nullopt;
	}
	remaining = 0;
	return REPLACEMENT_CHARACTER;
}

std::optional<char32_t> Utf8Codec::start(unsigned char byte) {
	remaining = 0;
	if (byte <= UTF8_ASCII_LAST) {
		return byte;
	}
	if ((byte & UTF8_TWO_BYTE_MASK) == UTF8_TWO_BYTE_TAG) {
		code = byte & UTF8_TWO_BYTE_BITS;
		smallest = UTF8_TWO_BYTE_FIRST;
		remaining = 1;
	} else if ((byte & UTF8_THREE_BYTE_MASK) == UTF8_THREE_BYTE_TAG) {
		code = byte & UTF8_THREE_BYTE_BITS;
		smallest = UTF8_THREE_BYTE_FIRST;
		remaining = 2;
	} else if ((byte & UTF8_FOUR_BYTE_MASK) == UTF8_FOUR_BYTE_TAG) {
		code = byte & UTF8_FOUR_BYTE_BITS;
		smallest = UTF8_FOUR_BYTE_FIRST;
		remaining = 3;
	} else {
		return REPLACEMENT_CHARACTER;
	}
	return std::nullopt;
}

std::string Utf8Codec::encode(char32_t code_point) {
	if (code_point > MAX_CODE_POINT || (code_point >= SURROGATE_FIRST && code_point <= SURROGATE_LAST)) {
		code_point = REPLACEMENT_CHARACTER;
	}

	std::string out;
	if (code_point < UTF8_TWO_BYTE_FIRST) {
		out.push_back(static_cast<char>(code_point));
		return out;
	}

	int continuations;
	unsigned char tag;
	if (code_point < UTF8_THREE_BYTE_FIRST) {
		continuations = 1;
		tag = UTF8_TWO_BYTE_TAG;
	} else if (code_point < UTF8_FOUR_BYTE_FIRST) {
		continuations = 2;
		tag = UTF8_THREE_BYTE_TAG;
	} else {
		continuations = 3;
		tag = UTF8_FOUR_BYTE_TAG;
	}

	out.push_back(static_cast<char>(tag | (code_point >> (UTF8_BITS_PER_CONTINUATION * continuations))));
	for (int i = continuations - 1; i >= 0; i--) {
		unsigned char bits = (code_point >> (UTF8_BITS_PER_CONTINUATION * i)) & UTF8_CONTINUATION_BITS;
		out.push_back(static_cast<char>(UTF8_CONTINUATION_TAG | bits));
	}
	return out;
}

int Utf8Codec::width(char32_t code_point) {
	static locale_t utf8 = newlocale(LC_CTYPE_MASK, UTF8_LOCALE.data(), nullptr);
	if (utf8 == nullptr || code_point < UTF8_TWO_BYTE_FIRST) {
		return 1;
	}
	int columns = wcwidth_l(static_cast<wchar_t>(code_point), utf8);
	if (columns == 0 || columns == WIDE_COLUMNS) {
		return columns;
	}
	return 1;
}
