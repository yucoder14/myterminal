#ifndef MYTERMINAL_UNICODE_H
#define MYTERMINAL_UNICODE_H

#include <cstddef>
#include <string_view>

constexpr char32_t REPLACEMENT_CHARACTER = 0xFFFD;
constexpr char32_t MAX_CODE_POINT = 0x10FFFF;
constexpr char32_t SURROGATE_FIRST = 0xD800;
constexpr char32_t SURROGATE_LAST = 0xDFFF;

constexpr unsigned char UTF8_ASCII_LAST = 0x7F;
constexpr unsigned char UTF8_CONTINUATION_MASK = 0xC0;
constexpr unsigned char UTF8_CONTINUATION_TAG = 0x80;
constexpr unsigned char UTF8_CONTINUATION_BITS = 0x3F;
constexpr unsigned char UTF8_TWO_BYTE_MASK = 0xE0;
constexpr unsigned char UTF8_TWO_BYTE_TAG = 0xC0;
constexpr unsigned char UTF8_TWO_BYTE_BITS = 0x1F;
constexpr unsigned char UTF8_THREE_BYTE_MASK = 0xF0;
constexpr unsigned char UTF8_THREE_BYTE_TAG = 0xE0;
constexpr unsigned char UTF8_THREE_BYTE_BITS = 0x0F;
constexpr unsigned char UTF8_FOUR_BYTE_MASK = 0xF8;
constexpr unsigned char UTF8_FOUR_BYTE_TAG = 0xF0;
constexpr unsigned char UTF8_FOUR_BYTE_BITS = 0x07;
constexpr int UTF8_BITS_PER_CONTINUATION = 6;

constexpr char32_t UTF8_TWO_BYTE_FIRST = 0x80;
constexpr char32_t UTF8_THREE_BYTE_FIRST = 0x800;
constexpr char32_t UTF8_FOUR_BYTE_FIRST = 0x10000;

constexpr std::size_t MAX_COMBINING_MARKS = 8;
constexpr int WIDE_COLUMNS = 2;

constexpr std::string_view UTF8_LOCALE = "en_US.UTF-8";

#endif
