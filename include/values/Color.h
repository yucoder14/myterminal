#ifndef MYTERMINAL_COLOR_H
#define MYTERMINAL_COLOR_H

enum class ColorKind {
	DEFAULT,
	INDEXED,
	RGB
};

struct Color {
	ColorKind kind = ColorKind::DEFAULT;
	unsigned char index = 0;
	unsigned char red = 0;
	unsigned char green = 0;
	unsigned char blue = 0;
};

inline bool operator==(const Color &a, const Color &b) {
	return a.kind == b.kind && a.index == b.index && a.red == b.red && a.green == b.green && a.blue == b.blue;
}

inline bool operator!=(const Color &a, const Color &b) {
	return !(a == b);
}

#endif
