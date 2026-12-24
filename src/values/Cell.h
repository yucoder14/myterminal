#pragma once

#include <cstdint>
#include <vector>

#include "Color.h"

/*
	A Cell is one character position on the screen. A wide character (CJK,
	emoji) takes two cells: the first holds the character with width 2, the
	second is a continuation cell with width 0 that is never drawn.
*/

inline constexpr uint16_t ATTR_BOLD = 1 << 0;
inline constexpr uint16_t ATTR_DIM = 1 << 1;
inline constexpr uint16_t ATTR_ITALIC = 1 << 2;
inline constexpr uint16_t ATTR_UNDERLINE = 1 << 3;
inline constexpr uint16_t ATTR_BLINK = 1 << 4;
inline constexpr uint16_t ATTR_INVERSE = 1 << 5;
inline constexpr uint16_t ATTR_HIDDEN = 1 << 6;
inline constexpr uint16_t ATTR_STRIKE = 1 << 7;

struct Style {
	Color fg, bg;
	uint16_t attrs = 0;

	bool operator==(const Style &o) const { return fg == o.fg && bg == o.bg && attrs == o.attrs; }
	bool operator!=(const Style &o) const { return !(*this == o); }
};

inline constexpr char32_t BLANK_CHAR = U' ';

struct Cell {
	char32_t ch = BLANK_CHAR;
	Style style;
	uint8_t width = 1;
};

// one screen row; wrapped is set when the text continued onto the next row
struct Line {
	std::vector<Cell> cells;
	bool wrapped = false;

	Line() = default;
	Line(int cols, const Cell &fill) : cells(cols, fill) {}
};
