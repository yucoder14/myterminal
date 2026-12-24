#ifndef MYTERMINAL_COLOR_H
#define MYTERMINAL_COLOR_H

#include <vector>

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

struct Rgb {
	unsigned char red = 0;
	unsigned char green = 0;
	unsigned char blue = 0;
};

enum class ColorFormat {
	RGB = 2,
	INDEXED = 5
};

inline const std::vector<Rgb> ANSI_PALETTE = {
	{0, 0, 0},
	{205, 0, 0},
	{0, 205, 0},
	{205, 205, 0},
	{0, 0, 238},
	{205, 0, 205},
	{0, 205, 205},
	{229, 229, 229},
	{127, 127, 127},
	{255, 0, 0},
	{0, 255, 0},
	{255, 255, 0},
	{92, 92, 255},
	{255, 0, 255},
	{0, 255, 255},
	{255, 255, 255},
};

constexpr int FOREGROUND_FIRST = 30;
constexpr int BACKGROUND_FIRST = 40;
constexpr int BRIGHT_FOREGROUND_FIRST = 90;
constexpr int BRIGHT_BACKGROUND_FIRST = 100;
constexpr int BASIC_COLOR_COUNT = 8;

constexpr int COLOR_CUBE_FIRST = 16;
constexpr int COLOR_CUBE_SIDE = 6;
constexpr int GRAYSCALE_FIRST = 232;
constexpr int GRAYSCALE_BASE = 8;
constexpr int GRAYSCALE_STEP = 10;
constexpr int COLOR_CUBE_BASE = 55;
constexpr int COLOR_CUBE_STEP = 40;

#endif
