#include "LineBuffer.h"

#include <algorithm>

LineBuffer::LineBuffer(int rows, int cols)
: lines(1), width(std::max(1, cols)), height(std::max(1, rows)) {
}

bool LineBuffer::pendingWrapActive() const {
	return pending_wrap && cursor_offset > 0 && cursor_offset % width == 0;
}

int LineBuffer::cursorSegment() const {
	if (pendingWrapActive()) {
		return (cursor_offset - 1) / width;
	}
	return cursor_offset / width;
}

int LineBuffer::cursorColumn() const {
	if (pendingWrapActive()) {
		return width - 1;
	}
	return cursor_offset % width;
}

int LineBuffer::contentRows(int line) const {
	int length = static_cast<int>(lines[line].size());
	return std::max(1, (length + width - 1) / width);
}

int LineBuffer::lineRows(int line) const {
	int rows = contentRows(line);
	if (line == cursor_line) {
		rows = std::max(rows, cursorSegment() + 1);
	}
	return rows;
}

const std::vector<std::pair<int, int>> &LineBuffer::layout() const {
	if (!layout_dirty) {
		return visible_rows;
	}

	std::vector<std::pair<int, int>> bottom_up;
	for (int line = static_cast<int>(lines.size()) - 1;
			line >= 0 && static_cast<int>(bottom_up.size()) < height; line--) {
		for (int segment = lineRows(line) - 1;
				segment >= 0 && static_cast<int>(bottom_up.size()) < height; segment--) {
			bottom_up.emplace_back(line, segment);
		}
	}

	visible_rows.assign(height, {-1, 0});
	std::reverse_copy(bottom_up.begin(), bottom_up.end(), visible_rows.begin());
	layout_dirty = false;
	return visible_rows;
}

void LineBuffer::blankRange(int line, int begin, int end) {
	std::vector<Cell> &cells = lines[line];
	int last = std::min(end, static_cast<int>(cells.size()));
	for (int i = std::max(0, begin); i < last; i++) {
		cells[i] = Cell{};
	}
}

void LineBuffer::appendEmptyLines(int count) {
	for (int i = 0; i < count; i++) {
		lines.emplace_back();
	}
	layout_dirty = true;
}

void LineBuffer::putChar(char c) {
	pending_wrap = false;

	std::vector<Cell> &line = lines[cursor_line];
	if (static_cast<int>(line.size()) <= cursor_offset) {
		line.resize(cursor_offset + 1);
	}
	line[cursor_offset].keycode = c;
	cursor_offset++;

	pending_wrap = (cursor_offset % width == 0);
	layout_dirty = true;
}

void LineBuffer::lineFeed() {
	int segment = cursorSegment();
	int column = cursorColumn();
	pending_wrap = false;

	if (segment + 1 < contentRows(cursor_line)) {
		cursor_offset = (segment + 1) * width + column;
	} else {
		if (cursor_line + 1 >= static_cast<int>(lines.size())) {
			lines.emplace_back();
		}
		cursor_line++;
		cursor_offset = column;
	}
	layout_dirty = true;
}

void LineBuffer::carriageReturn() {
	cursor_offset = cursorSegment() * width;
	pending_wrap = false;
	layout_dirty = true;
}

void LineBuffer::backspace() {
	int segment = cursorSegment();
	int column = cursorColumn();
	pending_wrap = false;

	cursor_offset = segment * width + std::max(0, column - 1);
	layout_dirty = true;
}

void LineBuffer::moveCursor(int row, int col) {
	row = std::clamp(row, 0, height - 1);
	col = std::clamp(col, 0, width - 1);

	const std::vector<std::pair<int, int>> &rows = layout();
	if (rows[row].first < 0) {
		int filled = static_cast<int>(std::count_if(rows.begin(), rows.end(),
				[](const std::pair<int, int> &entry) { return entry.first >= 0; }));
		appendEmptyLines(row - filled + 1);
	}

	std::pair<int, int> target = layout()[row];
	cursor_line = target.first;
	cursor_offset = target.second * width + col;
	pending_wrap = false;
	layout_dirty = true;
}

void LineBuffer::eraseInLine(int mode) {
	int row_begin = cursorSegment() * width;
	int at = row_begin + cursorColumn();
	int begin, end;

	switch (mode) {
		case 0:
			begin = at;
			end = row_begin + width;
			break;
		case 1:
			begin = row_begin;
			end = at + 1;
			break;
		case 2:
			begin = row_begin;
			end = row_begin + width;
			break;
		default:
			return;
	}

	std::vector<Cell> &line = lines[cursor_line];
	int length = static_cast<int>(line.size());
	if (begin >= length) {
		return;
	}
	if (end >= length) {
		line.resize(begin);
	} else {
		blankRange(cursor_line, begin, end);
	}
	layout_dirty = true;
}

void LineBuffer::eraseInDisplay(int mode) {
	switch (mode) {
		case 0: {
			int segment = cursorSegment();
			int at = segment * width + cursorColumn();
			int freed_rows = lineRows(cursor_line) - (segment + 1);
			for (int line = cursor_line + 1; line < static_cast<int>(lines.size()); line++) {
				freed_rows += lineRows(line);
			}

			std::vector<Cell> &line = lines[cursor_line];
			if (static_cast<int>(line.size()) > at) {
				line.resize(at);
			}
			lines.erase(lines.begin() + cursor_line + 1, lines.end());
			appendEmptyLines(freed_rows);
			break;
		}
		case 1: {
			std::vector<std::pair<int, int>> rows = layout();
			int cursor_row, cursor_col;
			cursor(cursor_row, cursor_col);
			for (int row = 0; row < cursor_row; row++) {
				if (rows[row].first >= 0) {
					int begin = rows[row].second * width;
					blankRange(rows[row].first, begin, begin + width);
				}
			}
			eraseInLine(1);
			break;
		}
		case 2: {
			int cursor_row, cursor_col;
			cursor(cursor_row, cursor_col);
			appendEmptyLines(height);
			moveCursor(cursor_row, cursor_col);
			break;
		}
		case 3: {
			int first_visible = layout()[0].first;
			if (first_visible > 0) {
				lines.erase(lines.begin(), lines.begin() + first_visible);
				cursor_line -= first_visible;
				layout_dirty = true;
			}
			break;
		}
		default:
			break;
	}
}

void LineBuffer::deleteChars(int count) {
	count = std::max(1, count);
	int segment = cursorSegment();
	int at = segment * width + cursorColumn();

	std::vector<Cell> &line = lines[cursor_line];
	int length = static_cast<int>(line.size());
	if (at >= length) {
		return;
	}

	int segment_end = std::min((segment + 1) * width, length);
	count = std::min(count, segment_end - at);
	line.erase(line.begin() + at, line.begin() + at + count);
	if ((segment + 1) * width < length) {
		line.insert(line.begin() + (segment_end - count), count, Cell{});
	}
	layout_dirty = true;
}

const Cell *LineBuffer::cellAt(int row, int col) const {
	if (row < 0 || row >= height || col < 0 || col >= width) {
		return nullptr;
	}

	const std::pair<int, int> &entry = layout()[row];
	if (entry.first < 0) {
		return nullptr;
	}

	const std::vector<Cell> &line = lines[entry.first];
	int index = entry.second * width + col;
	if (index >= static_cast<int>(line.size()) || line[index].keycode == 0) {
		return nullptr;
	}
	return &line[index];
}

void LineBuffer::cursor(int &row, int &col) const {
	const std::vector<std::pair<int, int>> &rows = layout();
	std::pair<int, int> position(cursor_line, cursorSegment());

	row = 0;
	for (int r = 0; r < height; r++) {
		if (rows[r] == position) {
			row = r;
			break;
		}
	}
	col = cursorColumn();
}

void LineBuffer::resize(int rows, int cols) {
	height = std::max(1, rows);
	width = std::max(1, cols);
	layout_dirty = true;
}
