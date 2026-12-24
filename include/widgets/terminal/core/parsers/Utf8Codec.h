#ifndef MYTERMINAL_UTF8CODEC_H
#define MYTERMINAL_UTF8CODEC_H

#include <optional>
#include <string>

class Utf8Codec {
public:
	std::optional<char32_t> decode(char byte);
	std::optional<char32_t> abort();
	static std::string encode(char32_t code_point);
	static int width(char32_t code_point);

private:
	std::optional<char32_t> start(unsigned char byte);

	char32_t code = 0;
	char32_t smallest = 0;
	int remaining = 0;
};

#endif
