#pragma once

/*
	Plain geometry used by the pane layout, kept free of wxWidgets so the
	layout can be tested on its own.
*/

struct Rect {
	int x = 0, y = 0, width = 0, height = 0;

	int right() const { return x + width; }
	int bottom() const { return y + height; }
	bool contains(int px, int py) const {
		return px >= x && px < right() && py >= y && py < bottom();
	}
	bool operator==(const Rect &o) const {
		return x == o.x && y == o.y && width == o.width && height == o.height;
	}
};

/*
	HORIZONTAL: the divider is horizontal, so the two panes are stacked
	top and bottom. VERTICAL: the divider is vertical, panes side by side.
*/
enum class Orientation { HORIZONTAL, VERTICAL };

enum class Direction { UP, DOWN, LEFT, RIGHT };

// pixels between two panes (the draggable divider)
inline constexpr int DIVIDER_SIZE = 4;
// coloured frame drawn around each pane inside its rectangle
inline constexpr int PANE_BORDER = 2;
// smallest share either side of a divider may be dragged to
inline constexpr double MIN_SPLIT_RATIO = 0.05;
// space between a pane's frame and its text
inline constexpr int PANE_PADDING = 4;
