#include "layers/Grid.h"

#include <algorithm>

Grid::Grid(int rows, int cols)
: num_rows(std::max(1, rows)), num_cols(std::max(1, cols)) {
	cells.assign(num_rows, std::vector<Cell>(num_cols));
}

void Grid::scrollUp() {
	cells.erase(cells.begin());
	cells.emplace_back(num_cols, blankCell());
}

void Grid::scrollDown() {
	cells.pop_back();
	cells.insert(cells.begin(), std::vector<Cell>(num_cols, blankCell()));
}

void Grid::clearRow(int row, int begin, int end) {
	int last = std::min(end, num_cols);
	for (int col = std::max(0, begin); col < last; col++) {
		cells[row][col] = blankCell();
	}
}

void Grid::putChar(char c) {
	if (pending_wrap) {
		pending_wrap = false;
		cursor_col = 0;
		lineFeed();
	}

	cells[cursor_row][cursor_col] = Cell{c, getPen()};
	if (cursor_col == num_cols - 1) {
		pending_wrap = true;
	} else {
		cursor_col++;
	}
}

void Grid::lineFeed() {
	pending_wrap = false;
	if (cursor_row == num_rows - 1) {
		scrollUp();
	} else {
		cursor_row++;
	}
}

void Grid::reverseIndex() {
	pending_wrap = false;
	if (cursor_row == 0) {
		scrollDown();
	} else {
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
	std::vector<Cell> &row = cells[cursor_row];
	row.erase(row.begin() + cursor_col, row.begin() + cursor_col + count);
	row.insert(row.end(), count, blankCell());
}

const Cell *Grid::cellAt(int row, int col) const {
	if (row < 0 || row >= num_rows || col < 0 || col >= num_cols) {
		return nullptr;
	}
	const Cell &cell = cells[row][col];
	return cell.keycode == 0 && cell.style == Style{} ? nullptr : &cell;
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
	}

	cursor_row = std::min(cursor_row, num_rows - 1);
	cursor_col = std::min(cursor_col, num_cols - 1);
	pending_wrap = false;
}
