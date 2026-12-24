#include "widgets/terminal/core/layers/Grid.h"

#include <algorithm>

#include "widgets/terminal/core/values/Unicode.h"

Grid::Grid(int rows, int cols)
: num_rows(std::max(1, rows)), num_cols(std::max(1, cols)), bottom_margin(num_rows - 1) {
	cells.assign(num_rows, std::vector<Cell>(num_cols));
}

int Grid::regionCount(int top, std::size_t count) const {
	return static_cast<int>(std::min<std::size_t>(count, bottom_margin - top + 1));
}

void Grid::shiftUp(int top, std::size_t count) {
	int shift = regionCount(top, count);
	cells.erase(cells.begin() + top, cells.begin() + top + shift);
	cells.insert(cells.begin() + bottom_margin + 1 - shift, shift, std::vector<Cell>(num_cols, blankCell()));
}

void Grid::shiftDown(int top, std::size_t count) {
	int shift = regionCount(top, count);
	cells.erase(cells.begin() + bottom_margin + 1 - shift, cells.begin() + bottom_margin + 1);
	cells.insert(cells.begin() + top, shift, std::vector<Cell>(num_cols, blankCell()));
}

void Grid::clearRow(int row, int begin, int end) {
	int first = std::max(0, begin);
	int last = std::min(end, num_cols);
	if (first >= last) {
		return;
	}
	breakWide(row, first);
	breakWide(row, last - 1);
	for (int col = first; col < last; col++) {
		cells[row][col] = blankCell();
	}
}

void Grid::breakWide(int row, int col) {
	if (col < 0 || col >= num_cols) {
		return;
	}
	std::vector<Cell> &line = cells[row];
	CellWidth width = line[col].width;
	if (width == CellWidth::SPACER) {
		line[col] = blankCell();
		if (col > 0 && line[col - 1].width == CellWidth::WIDE) {
			line[col - 1] = blankCell();
		}
	} else if (width == CellWidth::WIDE) {
		line[col] = blankCell();
		if (col + 1 < num_cols && line[col + 1].width == CellWidth::SPACER) {
			line[col + 1] = blankCell();
		}
	}
}

void Grid::putChar(char32_t c, int columns) {
	if (pending_wrap) {
		pending_wrap = false;
		cursor_col = 0;
		lineFeed();
	}

	bool wide = columns == WIDE_COLUMNS && num_cols >= WIDE_COLUMNS;
	int span = wide ? WIDE_COLUMNS : 1;
	if (cursor_col + span > num_cols) {
		cursor_col = 0;
		lineFeed();
	}

	for (int col = cursor_col; col < cursor_col + span; col++) {
		breakWide(cursor_row, col);
	}
	Cell cell{c, getPen(), wide ? CellWidth::WIDE : CellWidth::NARROW, {}};
	if (wide) {
		Cell spacer{0, getPen(), CellWidth::SPACER, {}};
		cells[cursor_row][cursor_col + 1] = spacer;
	}
	cells[cursor_row][cursor_col] = cell;

	if (cursor_col + span == num_cols) {
		cursor_col = num_cols - 1;
		pending_wrap = true;
	} else {
		cursor_col += span;
	}
}

void Grid::combineChar(char32_t mark) {
	int col = pending_wrap ? cursor_col : cursor_col - 1;
	if (col < 0) {
		return;
	}
	if (cells[cursor_row][col].width == CellWidth::SPACER && col > 0) {
		col--;
	}
	Cell &cell = cells[cursor_row][col];
	if (cell.combining.size() < MAX_COMBINING_MARKS) {
		cell.combining.push_back(mark);
	}
}

void Grid::lineFeed() {
	pending_wrap = false;
	if (cursor_row == bottom_margin) {
		shiftUp(top_margin, 1);
	} else if (cursor_row < num_rows - 1) {
		cursor_row++;
	}
}

void Grid::reverseIndex() {
	pending_wrap = false;
	if (cursor_row == top_margin) {
		shiftDown(top_margin, 1);
	} else if (cursor_row > 0) {
		cursor_row--;
	}
}

void Grid::carriageReturn() {
	pending_wrap = false;
	cursor_col = 0;
}

void Grid::backspace() {
	pending_wrap = false;
	cursor_col = std::max(0, cursor_col - 1);
}

void Grid::moveCursor(int row, int col) {
	pending_wrap = false;
	cursor_row = std::clamp(row, 0, num_rows - 1);
	cursor_col = std::clamp(col, 0, num_cols - 1);
}

void Grid::eraseInLine(EraseMode mode) {
	switch (mode) {
		case EraseMode::TO_END:
			clearRow(cursor_row, cursor_col, num_cols);
			break;
		case EraseMode::TO_START:
			clearRow(cursor_row, 0, cursor_col + 1);
			break;
		case EraseMode::ALL:
			clearRow(cursor_row, 0, num_cols);
			break;
		default:
			break;
	}
}

void Grid::eraseInDisplay(EraseMode mode) {
	switch (mode) {
		case EraseMode::TO_END:
			eraseInLine(EraseMode::TO_END);
			for (int row = cursor_row + 1; row < num_rows; row++) {
				clearRow(row, 0, num_cols);
			}
			break;
		case EraseMode::TO_START:
			for (int row = 0; row < cursor_row; row++) {
				clearRow(row, 0, num_cols);
			}
			eraseInLine(EraseMode::TO_START);
			break;
		case EraseMode::ALL:
		case EraseMode::SCROLLBACK:
			for (int row = 0; row < num_rows; row++) {
				clearRow(row, 0, num_cols);
			}
			break;
		default:
			break;
	}
}

void Grid::deleteChars(std::size_t count) {
	count = std::min(count, static_cast<std::size_t>(num_cols - cursor_col));
	if (count == 0) {
		return;
	}
	breakWide(cursor_row, cursor_col);
	breakWide(cursor_row, cursor_col + static_cast<int>(count) - 1);
	std::vector<Cell> &row = cells[cursor_row];
	row.erase(row.begin() + cursor_col, row.begin() + cursor_col + count);
	row.insert(row.end(), count, blankCell());
}

void Grid::insertChars(std::size_t count) {
	count = std::min(count, static_cast<std::size_t>(num_cols - cursor_col));
	if (count == 0) {
		return;
	}
	breakWide(cursor_row, cursor_col);
	if (num_cols - 1 - static_cast<int>(count) >= cursor_col) {
		breakWide(cursor_row, num_cols - 1 - static_cast<int>(count));
	}
	std::vector<Cell> &row = cells[cursor_row];
	row.insert(row.begin() + cursor_col, count, blankCell());
	row.resize(num_cols);
}

void Grid::eraseChars(std::size_t count) {
	count = std::min(count, static_cast<std::size_t>(num_cols - cursor_col));
	clearRow(cursor_row, cursor_col, cursor_col + static_cast<int>(count));
}

void Grid::setScrollRegion(int top, int bottom) {
	top = std::clamp(top, 0, num_rows - 1);
	bottom = std::clamp(bottom, 0, num_rows - 1);
	if (top >= bottom) {
		return;
	}
	top_margin = top;
	bottom_margin = bottom;
	moveCursor(0, 0);
}

void Grid::insertRows(std::size_t count) {
	if (cursor_row < top_margin || cursor_row > bottom_margin) {
		return;
	}
	shiftDown(cursor_row, count);
	cursor_col = 0;
	pending_wrap = false;
}

void Grid::deleteRows(std::size_t count) {
	if (cursor_row < top_margin || cursor_row > bottom_margin) {
		return;
	}
	shiftUp(cursor_row, count);
	cursor_col = 0;
	pending_wrap = false;
}

void Grid::scrollRegionUp(std::size_t count) {
	shiftUp(top_margin, count);
}

void Grid::scrollRegionDown(std::size_t count) {
	shiftDown(top_margin, count);
}

const Cell *Grid::cellAt(int row, int col) const {
	if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) {
		return nullptr;
	}
	const Cell &cell = cells[row][col];
	bool empty = cell.keycode == 0 && cell.style == Style{} && cell.width == CellWidth::NARROW && cell.combining.empty();
	return empty ? nullptr : &cell;
}

void Grid::cursor(int &row, int &col) const {
	row = cursor_row;
	col = cursor_col;
}

void Grid::resize(int rows, int cols) {
	num_rows = std::max(1, rows);
	num_cols = std::max(1, cols);

	cells.resize(num_rows);
	for (std::vector<Cell> &row : cells) {
		row.resize(num_cols);
		if (row.back().width == CellWidth::WIDE) {
			row.back() = Cell{};
		}
	}

	top_margin = 0;
	bottom_margin = num_rows - 1;
	cursor_row = std::min(cursor_row, num_rows - 1);
	cursor_col = std::min(cursor_col, num_cols - 1);
	pending_wrap = false;
}

int Grid::rowCount() const {
	return num_rows;
}
