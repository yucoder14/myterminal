#include "layers/Viewport.h"

Viewport::Viewport(int rows, int cols)
: render_grid(rows, cols) {
}

RenderGrid &Viewport::grid() {
	return render_grid;
}

const RenderGrid &Viewport::grid() const {
	return render_grid;
}

bool Viewport::followsBottom() const {
	if (!top || render_grid.altScreenActive()) {
		return true;
	}
	std::optional<LineBuffer::Row> screen_top = render_grid.mainScreen().screenTop();
	return !screen_top || *top >= *screen_top;
}

const std::vector<std::optional<LineBuffer::Row>> &Viewport::rows() const {
	const LineBuffer &screen = render_grid.mainScreen();
	if (cache_valid && cached_top == top && cached_revision == screen.revision()) {
		return view_rows;
	}

	std::size_t height = render_grid.getHeight();
	view_rows.assign(height, std::nullopt);
	LineBuffer::Row row = *top;
	for (std::size_t visual_row = 0; visual_row < height && screen.rowExists(row); visual_row++) {
		view_rows[visual_row] = row;
		if (!screen.rowBelow(row)) {
			break;
		}
	}

	cached_top = top;
	cached_revision = screen.revision();
	cache_valid = true;
	return view_rows;
}

const Cell *Viewport::cellAt(int row, int col) const {
	if (followsBottom()) {
		return render_grid.getActiveScreen().cellAt(row, col);
	}
	if (row < 0 || row >= render_grid.getHeight()) {
		return nullptr;
	}
	const std::optional<LineBuffer::Row> &entry = rows()[row];
	return entry ? render_grid.mainScreen().cellAtRow(*entry, col) : nullptr;
}

void Viewport::cursor(int &row, int &col) const {
	render_grid.getActiveScreen().cursor(row, col);
	if (followsBottom()) {
		return;
	}

	LineBuffer::Row position = render_grid.mainScreen().cursorRow();
	const std::vector<std::optional<LineBuffer::Row>> &visible = rows();
	row = -1;
	for (std::size_t visual_row = 0; visual_row < visible.size(); visual_row++) {
		if (visible[visual_row] == position) {
			row = static_cast<int>(visual_row);
			break;
		}
	}
}

void Viewport::scroll(int rows) {
	if (render_grid.altScreenActive()) {
		return;
	}
	const LineBuffer &screen = render_grid.mainScreen();
	std::optional<LineBuffer::Row> screen_top = screen.screenTop();
	if (!screen_top) {
		return;
	}

	LineBuffer::Row anchor = top ? *top : *screen_top;
	while (rows > 0 && screen.rowAbove(anchor)) {
		rows--;
	}
	while (rows < 0 && screen.rowBelow(anchor)) {
		rows++;
	}

	top = anchor;
	if (followsBottom()) {
		top.reset();
	}
}

void Viewport::scrollToBottom() {
	top.reset();
}

void Viewport::resize(int rows, int cols) {
	render_grid.resize(rows, cols);
	if (top) {
		top = render_grid.mainScreen().clampRow(*top);
		if (followsBottom()) {
			top.reset();
		}
	}
}

void Viewport::update() {
	std::size_t epoch = render_grid.mainScreen().historyEpoch();
	if (render_grid.altScreenActive() || epoch != seen_epoch) {
		top.reset();
	}
	seen_epoch = epoch;
}
