#pragma once

#include <cstdint>
#include <vector>

/*
	Colours as the terminal stores them (default, palette index or direct
	RGB), plus the palette used to turn them into real RGB when drawing.
*/

struct Rgb {
	uint8_t r = 0, g = 0, b = 0;
	bool operator==(const Rgb &o) const { return r == o.r && g == o.g && b == o.b; }
};

struct Color {
	enum class Kind : uint8_t { DEFAULT, INDEXED, RGB };

	Kind kind = Kind::DEFAULT;
	uint8_t index = 0;
	Rgb rgb;

	static Color indexed(int i) {
		Color c;
		c.kind = Kind::INDEXED;
		c.index = static_cast<uint8_t>(i);
		return c;
	}
	static Color direct(int r, int g, int b) {
		Color c;
		c.kind = Kind::RGB;
		c.rgb = {static_cast<uint8_t>(r), static_cast<uint8_t>(g), static_cast<uint8_t>(b)};
		return c;
	}
	bool operator==(const Color &o) const {
		if (kind != o.kind) return false;
		if (kind == Kind::INDEXED) return index == o.index;
		if (kind == Kind::RGB) return rgb == o.rgb;
		return true;
	}
	bool operator!=(const Color &o) const { return !(*this == o); }
};

inline constexpr Rgb DEFAULT_FOREGROUND{0xD8, 0xD8, 0xD8};
inline constexpr Rgb DEFAULT_BACKGROUND{0x1C, 0x1C, 0x1E};
inline constexpr Rgb CURSOR_COLOR{0xD8, 0xD8, 0xD8};
inline constexpr Rgb SELECTION_COLOR{0x3A, 0x5A, 0x8C};

// the 16 ANSI colours (normal 0-7, bright 8-15)
inline const std::vector<Rgb> ANSI_COLORS = {
	{0x00, 0x00, 0x00}, {0xCD, 0x31, 0x31}, {0x0D, 0xBC, 0x79}, {0xE5, 0xE5, 0x10},
	{0x24, 0x72, 0xC8}, {0xBC, 0x3F, 0xBC}, {0x11, 0xA8, 0xCD}, {0xE5, 0xE5, 0xE5},
	{0x66, 0x66, 0x66}, {0xF1, 0x4C, 0x4C}, {0x23, 0xD1, 0x8B}, {0xF5, 0xF5, 0x43},
	{0x3B, 0x8E, 0xEA}, {0xD6, 0x70, 0xD6}, {0x29, 0xB8, 0xDB}, {0xFF, 0xFF, 0xFF},
};

inline constexpr int ANSI_COLOR_COUNT = 16;
inline constexpr int CUBE_START = 16;
inline constexpr int GRAY_START = 232;

// xterm 256 colour palette: 16 ANSI colours, a 6x6x6 cube, 24 grays
inline Rgb paletteColor(int index) {
	if (index < ANSI_COLOR_COUNT) return ANSI_COLORS.at(index);
	if (index < GRAY_START) {
		int i = index - CUBE_START;
		auto level = [](int v) { return static_cast<uint8_t>(v == 0 ? 0 : 55 + v * 40); };
		return {level(i / 36), level((i / 6) % 6), level(i % 6)};
	}
	auto gray = static_cast<uint8_t>(8 + (index - GRAY_START) * 10);
	return {gray, gray, gray};
}

// pane frames drawn by TabPage
inline constexpr Rgb PANE_DIVIDER_COLOR{0x3A, 0x3A, 0x3C};
inline constexpr Rgb PANE_FOCUS_COLOR{0x9A, 0x9A, 0xA0};
inline constexpr Rgb PANE_SELECTED_COLOR{0x3B, 0x8E, 0xEA};
inline constexpr Rgb PANE_SYNCED_COLOR{0xE0, 0x8A, 0x2C};
inline constexpr Rgb SCROLL_INDICATOR_COLOR{0xE0, 0x8A, 0x2C};

// the RGB a stored colour is drawn with; bold brightens the 8 basic colours
inline Rgb resolveColor(const Color &c, bool foreground, bool bold) {
	switch (c.kind) {
		case Color::Kind::INDEXED: {
			int index = c.index;
			if (foreground && bold && index < ANSI_COLOR_COUNT / 2) index += ANSI_COLOR_COUNT / 2;
			return paletteColor(index);
		}
		case Color::Kind::RGB:
			return c.rgb;
		default:
			return foreground ? DEFAULT_FOREGROUND : DEFAULT_BACKGROUND;
	}
}

// halfway between two colours (dim text)
inline Rgb blend(const Rgb &a, const Rgb &b) {
	return {static_cast<uint8_t>((a.r + b.r) / 2), static_cast<uint8_t>((a.g + b.g) / 2),
		static_cast<uint8_t>((a.b + b.b) / 2)};
}
