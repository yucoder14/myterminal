#ifndef MYTERMINAL_PANES_H
#define MYTERMINAL_PANES_H

#include <cstddef>

#include "widgets/terminal/core/values/Color.h"

enum class Orientation {
	STACKED,
	SIDE_BY_SIDE
};

enum class Direction {
	LEFT,
	RIGHT,
	UP,
	DOWN
};

struct Rect {
	int x = 0;
	int y = 0;
	int width = 0;
	int height = 0;
};

struct Sash {
	Rect rect;
	Orientation orientation = Orientation::STACKED;
	std::size_t node = 0;
};

constexpr int SASH_PIXELS = 4;
constexpr int FRAME_PIXELS = SASH_PIXELS / 2;
constexpr int MIN_PANE_PIXELS = 40;
constexpr double HALF = 0.5;

constexpr int SPLIT_STACKED_KEY = ':';
constexpr int SPLIT_STACKED_UNSHIFTED_KEY = ';';
constexpr int SPLIT_SIDE_BY_SIDE_KEY = '"';
constexpr int SPLIT_SIDE_BY_SIDE_UNSHIFTED_KEY = '\'';
constexpr int SYNC_KEY = 'S';
constexpr int NORMALIZE_KEY = 'N';

constexpr Rgb DIVIDER_COLOUR{60, 60, 60};
constexpr Rgb ACTIVE_COLOUR{110, 110, 110};
constexpr Rgb SELECTED_COLOUR{60, 140, 230};
constexpr Rgb SYNCED_COLOUR{230, 150, 40};

#endif
