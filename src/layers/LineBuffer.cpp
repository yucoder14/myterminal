#include "layers/LineBuffer.h"

#include <algorithm>

LineBuffer::LineBuffer(int rows, int cols)
: lines(1), width(std::max(1, cols)), height(std::max(1, rows)) {
}

bool LineBuffer::pendingWrapActive() const {
	return pending_wrap && cursor_offset > 0 && cursor_offset % width == 0;
}

std::size_t LineBuffer::cursorSegment() const {
	if (pendingWrapActive()) {
		return (cursor_offset - 1) / width;
	}
	return cursor_offset / width;
}

std::size_t LineBuffer::cursorColumn() const {
	if (pendingWrapActive()) {
		return width - 1;
	}
	return cursor_offset % width;
}

std::size_t LineBuffer::contentRows(std::size_t line) const {
	std::size_t length = lines[line].size();
	return std::max<std::size_t>(1, (length + width - 1) / width);
}

std::size_t LineBuffer::lineRows(std::size_t line) const {
	std::size_t rows = contentRows(line);
	if (line == cursor_line) {
		rows = std::max(rows, cursorSegment() + 1);
	}
	return rows;
}

const std::vector<std::optional<LineBuffer::Row>> &LineBuffer::layout() const {
	if (!layout_dirty) {
		return visible_rows;
	}

	std::vector<Row> bottom_up;
	for (std::size_t line = lines.size(); line-- > 0 && bottom_up.size() < height;) {
		for (std::size_t segment = lineRows(line); segment-- > 0 && bottom_up.size() < height;) {
			bottom_up.emplace_back(line, segment);
		}
	}

	visible_rows.assign(height, std::nullopt);
	std::reverse_copy(bottom_up.begin(), bottom_up.end(), visible_rows.begin());
	layout_dirty = false;
	return visible_rows;
}

bool LineBuffer::followsBottom() const {
	if (!view_top) {
		return true;
	}
	const std::optional<Row> &screen_top = layout()[0];
	return !screen_top || *view_top >= *screen_top;
}

const std::vector<std::optional<LineBuffer::Row>> &LineBuffer::viewport() const {
	if (followsBottom()) {
		return layout();
	}
	if (!view_dirty) {
		return view_rows;
	}

	view_rows.assign(height, std::nullopt);
	std::size_t line = view_top->first;
	std::size_t segment = view_top->second;
	for (std::size_t row = 0; row < height && line < lines.size();) {
		if (segment < lineRows(line)) {
			view_rows[row++] = Row(line, segment++);
		} else {
			line++;
			segment = 0;
		}
	}
	view_dirty = false;
	return view_rows;
}

void LineBuffer::markDirty() {
	layout_dirty = true;
	view_dirty = true;
}

void LineBuffer::blankRange(std::size_t line, std::size_t begin, std::size_t end) {
	Cell blank = blankCell();
	std::vector<Cell> &cells = lines[line];
	if (blank.style != Style{} && cells.size() < end) {
		cells.resize(end);
	}
	std::size_t last = std::min(end, cells.size());
	for (std::size_t i = begin; i < last; i++) {
		cells[i] = blank;
	}
}

void LineBuffer::appendEmptyLines(std::size_t count) {
	Cell blank = blankCell();
	bool coloured = blank.style != Style{};
	for (std::size_t i = 0; i < count; i++) {
		if (coloured) {
			lines.emplace_back(width, blank);
		} else {
			lines.emplace_back();
		}
	}
	markDirty();
}

void LineBuffer::putChar(char c) {
	pending_wrap = false;

	std::vector<Cell> &line = lines[cursor_line];
	if (line.size() <= cursor_offset) {
		line.resize(cursor_offset + 1);
	}
	line[cursor_offset] = Cell{c, getPen()};
	cursor_offset++;

	pending_wrap = (cursor_offset % width == 0);
	markDirty();
}

void LineBuffer::lineFeed() {
	std::size_t segment = cursorSegment();
	std::size_t column = cursorColumn();
	pending_wrap = false;

	if (segment + 1 < contentRows(cursor_line)) {
		cursor_offset = (segment + 1) * width + column;
	} else {
		if (cursor_line + 1 >= lines.size()) {
			lines.emplace_back();
		}
		cursor_line++;
		cursor_offset = column;
	}
	markDirty();
}

void LineBuffer::reverseIndex() {
	int row, col;
	cursor(row, col);
	if (row > 0) {
		moveCursor(row - 1, col);
	} else {
		pending_wrap = false;
		markDirty();
	}
}

void LineBuffer::carriageReturn() {
	cursor_offset = cursorSegment() * width;
	pending_wrap = false;
	markDirty();
}

void LineBuffer::backspace() {
	std::size_t segment = cursorSegment();
	std::size_t column = cursorColumn();
	pending_wrap = false;

	cursor_offset = segment * width + (column > 0 ? column - 1 : 0);
	markDirty();
}

void LineBuffer::moveCursor(int row, int col) {
	std::size_t target_row = std::min<std::size_t>(std::max(row, 0), height - 1);
	std::size_t target_col = std::min<std::size_t>(std::max(col, 0), width - 1);

	const std::vector<std::optional<Row>> &rows = layout();
	if (!rows[target_row]) {
		std::size_t filled = 0;
		while (filled < rows.size() && rows[filled]) {
			filled++;
		}
		appendEmptyLines(target_row - filled + 1);
	}

	Row target = *layout()[target_row];
	cursor_line = target.first;
	cursor_offset = target.second * width + target_col;
	pending_wrap = false;
	markDirty();
}

void LineBuffer::eraseInLine(EraseMode mode) {
	std::size_t row_begin = cursorSegment() * width;
	std::size_t at = row_begin + cursorColumn();
	std::size_t begin, end;

	switch (mode) {
		case EraseMode::TO_END:
			begin = at;
			end = row_begin + width;
			break;
		case EraseMode::TO_START:
			begin = row_begin;
			end = at + 1;
			break;
		case EraseMode::ALL:
			begin = row_begin;
			end = row_begin + width;
			break;
		default:
			return;
	}

	std::vector<Cell> &line = lines[cursor_line];
	std::size_t length = line.size();
	if (blankCell().style != Style{}) {
		blankRange(cursor_line, begin, end);
	} else if (begin >= length) {
		return;
	} else if (end >= length) {
		line.resize(begin);
	} else {
		blankRange(cursor_line, begin, end);
	}
	markDirty();
}

void LineBuffer::eraseInDisplay(EraseMode mode) {
	switch (mode) {
		case EraseMode::TO_END: {
			std::size_t segment = cursorSegment();
			std::size_t at = segment * width + cursorColumn();
			std::size_t freed_rows = lineRows(cursor_line) - (segment + 1);
			for (std::size_t line = cursor_line + 1; line < lines.size(); line++) {
				freed_rows += lineRows(line);
			}

			std::vector<Cell> &line = lines[cursor_line];
			if (blankCell().style != Style{}) {
				int cursor_row, cursor_col;
				cursor(cursor_row, cursor_col);
				freed_rows = std::max(freed_rows, height - 1 - cursor_row);
				blankRange(cursor_line, at, (segment + 1) * width);
			} else if (line.size() > at) {
				line.resize(at);
			}
			lines.erase(lines.begin() + cursor_line + 1, lines.end());
			appendEmptyLines(freed_rows);
			break;
		}
		case EraseMode::TO_START: {
			std::vector<std::optional<Row>> rows = layout();
			int cursor_row, cursor_col;
			cursor(cursor_row, cursor_col);
			for (int row = 0; row < cursor_row; row++) {
				if (rows[row]) {
					std::size_t begin = rows[row]->second * width;
					blankRange(rows[row]->first, begin, begin + width);
				}
			}
			eraseInLine(EraseMode::TO_START);
			break;
		}
		case EraseMode::ALL: {
			int cursor_row, cursor_col;
			cursor(cursor_row, cursor_col);
			appendEmptyLines(height);
			moveCursor(cursor_row, cursor_col);
			break;
		}
		case EraseMode::SCROLLBACK: {
			const std::optional<Row> &top = layout()[0];
			if (top && top->first > 0) {
				std::size_t first_visible = top->first;
				lines.erase(lines.begin(), lines.begin() + first_visible);
				cursor_line -= first_visible;
				markDirty();
			}
			scrollViewToBottom();
			break;
		}
		default:
			break;
	}
}

void LineBuffer::deleteChars(std::size_t count) {
	std::size_t segment = cursorSegment();
	std::size_t at = segment * width + cursorColumn();

	std::vector<Cell> &line = lines[cursor_line];
	std::size_t length = line.size();
	if (at >= length) {
		return;
	}

	std::size_t segment_end = std::min((segment + 1) * width, length);
	count = std::min(count, segment_end - at);
	line.erase(line.begin() + at, line.begin() + at + count);
	Cell blank = blankCell();
	if ((segment + 1) * width < length || blank.style != Style{}) {
		line.insert(line.begin() + (segment_end - count), count, blank);
	}
	markDirty();
}

void LineBuffer::insertChars(std::size_t count) {
	std::size_t segment = cursorSegment();
	std::size_t at = segment * width + cursorColumn();

	std::vector<Cell> &line = lines[cursor_line];
	std::size_t length = line.size();
	if (at >= length) {
		return;
	}

	std::size_t row_end = (segment + 1) * width;
	count = std::min(count, row_end - at);
	line.insert(line.begin() + at, count, blankCell());

	std::size_t drop_begin = std::max(at + count, row_end);
	std::size_t drop_end = std::min(length, row_end) + count;
	if (drop_begin < drop_end) {
		line.erase(line.begin() + drop_begin, line.begin() + drop_end);
	}
	markDirty();
}

void LineBuffer::eraseChars(std::size_t count) {
	std::size_t segment = cursorSegment();
	std::size_t at = segment * width + cursorColumn();
	count = std::min(count, (segment + 1) * width - at);
	blankRange(cursor_line, at, at + count);
	markDirty();
}

void LineBuffer::setScrollRegion(int top, int bottom) {
	int last = static_cast<int>(height) - 1;
	if (std::clamp(top, 0, last) < std::clamp(bottom, 0, last)) {
		moveCursor(0, 0);
	}
}

void LineBuffer::insertRows(std::size_t) {
}

void LineBuffer::deleteRows(std::size_t) {
}

void LineBuffer::scrollRegionUp(std::size_t) {
}

void LineBuffer::scrollRegionDown(std::size_t) {
}

const Cell *LineBuffer::cellAt(int row, int col) const {
	if (row < 0 || col < 0) {
		return nullptr;
	}
	std::size_t visual_row = row;
	std::size_t visual_col = col;
	if (visual_row >= height || visual_col >= width) {
		return nullptr;
	}

	const std::optional<Row> &entry = viewport()[visual_row];
	if (!entry) {
		return nullptr;
	}

	const std::vector<Cell> &line = lines[entry->first];
	std::size_t index = entry->second * width + visual_col;
	if (index >= line.size() || (line[index].keycode == 0 && line[index].style == Style{})) {
		return nullptr;
	}
	return &line[index];
}

void LineBuffer::cursor(int &row, int &col) const {
	const std::vector<std::optional<Row>> &rows = layout();
	Row position(cursor_line, cursorSegment());

	row = 0;
	for (std::size_t visual_row = 0; visual_row < height; visual_row++) {
		if (rows[visual_row] == position) {
			row = visual_row;
			break;
		}
	}
	col = cursorColumn();
}

int LineBuffer::rowCount() const {
	return static_cast<int>(height);
}

void LineBuffer::viewCursor(int &row, int &col) const {
	const std::vector<std::optional<Row>> &rows = viewport();
	Row position(cursor_line, cursorSegment());

	row = -1;
	for (std::size_t visual_row = 0; visual_row < height; visual_row++) {
		if (rows[visual_row] == position) {
			row = visual_row;
			break;
		}
	}
	col = cursorColumn();
}

void LineBuffer::resize(int rows, int cols) {
	height = std::max(1, rows);
	width = std::max(1, cols);
	markDirty();

	if (view_top && view_top->first < lines.size()) {
		view_top->second = std::min(view_top->second, lineRows(view_top->first) - 1);
	}
	if (followsBottom()) {
		view_top.reset();
	}
}

void LineBuffer::scrollView(int rows) {
	const std::optional<Row> &screen_top = layout()[0];
	if (!screen_top) {
		return;
	}

	Row top = view_top ? *view_top : *screen_top;
	for (; rows > 0; rows--) {
		if (top.second > 0) {
			top.second--;
		} else if (top.first > 0) {
			top.first--;
			top.second = lineRows(top.first) - 1;
		} else {
			break;
		}
	}
	for (; rows < 0; rows++) {
		if (top.second + 1 < lineRows(top.first)) {
			top.second++;
		} else if (top.first + 1 < lines.size()) {
			top.first++;
			top.second = 0;
		} else {
			break;
		}
	}

	view_top = top;
	if (followsBottom()) {
		view_top.reset();
	}
	view_dirty = true;
}

void LineBuffer::scrollViewToBottom() {
	view_top.reset();
	view_dirty = true;
}
