#ifndef MYTERMINAL_CELL_H
#define MYTERMINAL_CELL_H

#include <string>

#include "widgets/terminal/core/values/Color.h"

struct Style {
	Color foreground;
	Color background;
	bool bold = false;
	bool dim = false;
	bool italic = false;
	bool underline = false;
	bool inverse = false;
	bool hidden = false;
	bool strikethrough = false;
};

inline bool operator==(const Style &a, const Style &b) {
	return a.foreground == b.foreground && a.background == b.background && a.bold == b.bold && a.dim == b.dim
		&& a.italic == b.italic && a.underline == b.underline && a.inverse == b.inverse && a.hidden == b.hidden
		&& a.strikethrough == b.strikethrough;
}

inline bool operator!=(const Style &a, const Style &b) {
	return !(a == b);
}

enum class CellWidth {
	NARROW,
	WIDE,
	SPACER
};

struct Cell {
	char32_t keycode = 0;
	Style style;
	CellWidth width = CellWidth::NARROW;
	std::u32string combining;
};

enum class SgrCode {
	RESET = 0,
	BOLD = 1,
	DIM = 2,
	ITALIC = 3,
	UNDERLINE = 4,
	BLINK = 5,
	INVERSE = 7,
	HIDDEN = 8,
	STRIKETHROUGH = 9,
	NORMAL_INTENSITY = 22,
	NOT_ITALIC = 23,
	NOT_UNDERLINED = 24,
	NOT_BLINKING = 25,
	NOT_INVERSE = 27,
	NOT_HIDDEN = 28,
	NOT_STRIKETHROUGH = 29,
	FOREGROUND_EXTENDED = 38,
	FOREGROUND_DEFAULT = 39,
	BACKGROUND_EXTENDED = 48,
	BACKGROUND_DEFAULT = 49
};

#endif
