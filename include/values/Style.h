#ifndef MYTERMINAL_STYLE_H
#define MYTERMINAL_STYLE_H

#include "values/Color.h"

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

#endif
