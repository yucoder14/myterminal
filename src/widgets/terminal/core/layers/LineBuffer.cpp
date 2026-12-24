#include "widgets/terminal/core/layers/LineBuffer.h"

#include <algorithm>

#include "widgets/terminal/core/values/Unicode.h"

LineBuffer::LineBuffer(int rows, int cols)
: lines(1), width(std::max(1, cols)), height(std::max(1, rows)) {
}

std::size_t LineBuffer::segmentEnd(std::size_t line, std::size_t begin) const {
	std::size_t end = begin + width;
	const Line &entry = lines[line];
	if (entry.wide_cells > 0 && width > 1 && end - 1 < entry.cells.size()
			&& entry.cells[end - 1].width == CellWidth::WIDE) {
		return end - 1;
	}
	return end;
}

std::size_t LineBuffer::segmentBegin(std::size_t line, std::size_t segment) const {
	if (lines[line].wide_cells == 0) {
		return segment * width;
	}
	std::size_t begin = 0;
	for (std::size_t i = 0; i < segment; i++) {
		begin = segmentEnd(line, begin);
	}
	return begin;
}

std::size_t LineBuffer::segmentOf(std::size_t line, std::size_t offset) const {
	if (lines[line].wide_cells == 0) {
		return offset / width;
	}
	std::size_t segment = 0;
	std::size_t begin = 0;
	for (std::size_t end = segmentEnd(line, begin); end <= offset; end = segmentEnd(line, begin)) {
		begin = end;
		segment++;
	}
	return segment;
}

bool LineBuffer::pendingWrapActive() const {
	return pending_wrap && cursor_offset > 0
		&& segmentOf(cursor_line, cursor_offset - 1) != segmentOf(cursor_line, cursor_offset);
}

std::size_t LineBuffer::cursorSegment() const {
	if (pendingWrapActive()) {
		return segmentOf(cursor_line, cursor_offset - 1);
	}
	return segmentOf(cursor_line, cursor_offset);
}

std::size_t LineBuffer::cursorColumn() const {
	std::size_t begin = segmentBegin(cursor_line, cursorSegment());
	if (pendingWrapActive()) {
		return cursor_offset - 1 - begin;
	}
	return cursor_offset - begin;
}

std::size_t LineBuffer::contentRows(std::size_t line) const {
	std::size_t length = lines[line].cells.size();
	if (lines[line].wide_cells == 0) {
		return std::max<std::size_t>(1, (length + width - 1) / width);
	}
	std::size_t rows = 0;
	std::size_t begin = 0;
	do {
		begin = segmentEnd(line, begin);
		rows++;
	} while (begin < length);
	return rows;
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

void LineBuffer::markDirty() {
	layout_dirty = true;
	revision_count++;
}

void LineBuffer::setCell(std::size_t line, std::size_t offset, const Cell &cell) {
	Line &entry = lines[line];
	if (entry.cells[offset].width == CellWidth::WIDE) {
		entry.wide_cells--;
	}
	if (cell.width == CellWidth::WIDE) {
		entry.wide_cells++;
	}
	entry.cells[offset] = cell;
}

void LineBuffer::recountWide(std::size_t line) {
	Line &entry = lines[line];
	entry.wide_cells = static_cast<std::size_t>(std::count_if(entry.cells.begin(), entry.cells.end(), [](const Cell &cell) {
		return cell.width == CellWidth::WIDE;
	}));
}

void LineBuffer::breakWide(std::size_t line, std::size_t offset) {
	std::vector<Cell> &cells = lines[line].cells;
	if (offset >= cells.size()) {
		return;
	}
	Cell blank = blankCell();
	CellWidth kind = cells[offset].width;
	if (kind == CellWidth::SPACER) {
		setCell(line, offset, blank);
		if (offset > 0 && cells[offset - 1].width == CellWidth::WIDE) {
			setCell(line, offset - 1, blank);
		}
	} else if (kind == CellWidth::WIDE) {
		setCell(line, offset, blank);
		if (offset + 1 < cells.size() && cells[offset + 1].width == CellWidth::SPACER) {
			setCell(line, offset + 1, blank);
		}
	}
}

void LineBuffer::truncateLine(std::size_t line, std::size_t length) {
	breakWide(line, length);
	lines[line].cells.resize(length);
	recountWide(line);
}

void LineBuffer::blankRange(std::size_t line, std::size_t begin, std::size_t end) {
	Cell blank = blankCell();
	std::vector<Cell> &cells = lines[line].cells;
	if (blank.style != Style{} && cells.size() < end) {
		cells.resize(end);
	}
	std::size_t last = std::min(end, cells.size());
	if (begin >= last) {
		return;
	}
	breakWide(line, begin);
	breakWide(line, last - 1);
	for (std::size_t i = begin; i < last; i++) {
		setCell(line, i, blank);
	}
}

void LineBuffer::appendEmptyLines(std::size_t count) {
	Cell blank = blankCell();
	bool coloured = blank.style != Style{};
	for (std::size_t i = 0; i < count; i++) {
		lines.emplace_back();
		if (coloured) {
			lines.back().cells.assign(width, blank);
		}
	}
	markDirty();
}

void LineBuffer::putChar(char32_t c, int columns) {
	pending_wrap = false;

	std::size_t span = columns == WIDE_COLUMNS ? WIDE_COLUMNS : 1;
	std::vector<Cell> &cells = lines[cursor_line].cells;
	if (cells.size() < cursor_offset + span) {
		cells.resize(cursor_offset + span);
	}
	for (std::size_t i = 0; i < span; i++) {
		breakWide(cursor_line, cursor_offset + i);
	}

	Cell cell{c, getPen(), span == WIDE_COLUMNS ? CellWidth::WIDE : CellWidth::NARROW, {}};
	if (span == WIDE_COLUMNS) {
		Cell spacer{0, getPen(), CellWidth::SPACER, {}};
		setCell(cursor_line, cursor_offset + 1, spacer);
	}
	setCell(cursor_line, cursor_offset, cell);
	cursor_offset += span;

	pending_wrap = true;
	markDirty();
}

void LineBuffer::combineChar(char32_t mark) {
	std::vector<Cell> &cells = lines[cursor_line].cells;
	if (cursor_offset == 0 || cursor_offset > cells.size()) {
		return;
	}
	std::size_t target = cursor_offset - 1;
	if (cells[target].width == CellWidth::SPACER && target > 0) {
		target--;
	}
	Cell &cell = cells[target];
	if (cell.combining.size() < MAX_COMBINING_MARKS) {
		cell.combining.push_back(mark);
	}
	markDirty();
}

void LineBuffer::lineFeed() {
	std::size_t segment = cursorSegment();
	std::size_t column = cursorColumn();
	pending_wrap = false;

	if (segment + 1 < contentRows(cursor_line)) {
		cursor_offset = segmentBegin(cursor_line, segment + 1) + column;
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
	cursor_offset = segmentBegin(cursor_line, cursorSegment());
	pending_wrap = false;
	markDirty();
}

void LineBuffer::backspace() {
	std::size_t segment = cursorSegment();
	std::size_t column = cursorColumn();
	pending_wrap = false;

	cursor_offset = segmentBegin(cursor_line, segment) + (column > 0 ? column - 1 : 0);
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
	std::size_t begin = segmentBegin(cursor_line, target.second);
	std::size_t end = segmentEnd(cursor_line, begin);
	cursor_offset = begin + std::min(target_col, end - begin - 1);
	pending_wrap = false;
	markDirty();
}

void LineBuffer::eraseInLine(EraseMode mode) {
	std::size_t row_begin = segmentBegin(cursor_line, cursorSegment());
	std::size_t row_end = segmentEnd(cursor_line, row_begin);
	std::size_t at = row_begin + cursorColumn();
	std::size_t begin, end;

	switch (mode) {
		case EraseMode::TO_END:
			begin = at;
			end = row_end;
			break;
		case EraseMode::TO_START:
			begin = row_begin;
			end = at + 1;
			break;
		case EraseMode::ALL:
			begin = row_begin;
			end = row_end;
			break;
		default:
			return;
	}

	std::size_t length = lines[cursor_line].cells.size();
	if (blankCell().style != Style{}) {
		blankRange(cursor_line, begin, end);
	} else if (begin >= length) {
		return;
	} else if (end >= length) {
		truncateLine(cursor_line, begin);
	} else {
		blankRange(cursor_line, begin, end);
	}
	markDirty();
}

void LineBuffer::eraseInDisplay(EraseMode mode) {
	switch (mode) {
		case EraseMode::TO_END: {
			std::size_t segment = cursorSegment();
			std::size_t row_begin = segmentBegin(cursor_line, segment);
			std::size_t at = row_begin + cursorColumn();
			std::size_t freed_rows = lineRows(cursor_line) - (segment + 1);
			for (std::size_t line = cursor_line + 1; line < lines.size(); line++) {
				freed_rows += lineRows(line);
			}

			if (blankCell().style != Style{}) {
				int cursor_row, cursor_col;
				cursor(cursor_row, cursor_col);
				freed_rows = std::max(freed_rows, height - 1 - cursor_row);
				blankRange(cursor_line, at, segmentEnd(cursor_line, row_begin));
			} else if (lines[cursor_line].cells.size() > at) {
				truncateLine(cursor_line, at);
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
					std::size_t begin = segmentBegin(rows[row]->first, rows[row]->second);
					blankRange(rows[row]->first, begin, segmentEnd(rows[row]->first, begin));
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
				history_epoch++;
				markDirty();
			}
			break;
		}
		default:
			break;
	}
}

void LineBuffer::deleteChars(std::size_t count) {
	std::size_t row_begin = segmentBegin(cursor_line, cursorSegment());
	std::size_t row_end = segmentEnd(cursor_line, row_begin);
	std::size_t at = row_begin + cursorColumn();

	std::vector<Cell> &line = lines[cursor_line].cells;
	std::size_t length = line.size();
	if (at >= length || count == 0) {
		return;
	}

	std::size_t segment_end = std::min(row_end, length);
	count = std::min(count, segment_end - at);
	breakWide(cursor_line, at);
	breakWide(cursor_line, at + count - 1);
	line.erase(line.begin() + at, line.begin() + at + count);
	Cell blank = blankCell();
	if (row_end < length || blank.style != Style{}) {
		line.insert(line.begin() + (segment_end - count), count, blank);
	}
	recountWide(cursor_line);
	markDirty();
}

void LineBuffer::insertChars(std::size_t count) {
	std::size_t row_begin = segmentBegin(cursor_line, cursorSegment());
	std::size_t row_end = segmentEnd(cursor_line, row_begin);
	std::size_t at = row_begin + cursorColumn();

	std::vector<Cell> &line = lines[cursor_line].cells;
	std::size_t length = line.size();
	if (at >= length || count == 0) {
		return;
	}

	count = std::min(count, row_end - at);
	breakWide(cursor_line, at);
	if (row_end - count > at) {
		breakWide(cursor_line, row_end - count - 1);
	}
	line.insert(line.begin() + at, count, blankCell());

	std::size_t drop_begin = std::max(at + count, row_end);
	std::size_t drop_end = std::min(length, row_end) + count;
	if (drop_begin < drop_end) {
		line.erase(line.begin() + drop_begin, line.begin() + drop_end);
	}
	recountWide(cursor_line);
	markDirty();
}

void LineBuffer::eraseChars(std::size_t count) {
	std::size_t row_begin = segmentBegin(cursor_line, cursorSegment());
	std::size_t at = row_begin + cursorColumn();
	count = std::min(count, segmentEnd(cursor_line, row_begin) - at);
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

	const std::optional<Row> &entry = layout()[visual_row];
	if (!entry) {
		return nullptr;
	}
	return cellAtRow(*entry, col);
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

void LineBuffer::resize(int rows, int cols) {
	height = std::max(1, rows);
	width = std::max(1, cols);
	markDirty();
}

std::optional<LineBuffer::Row> LineBuffer::screenTop() const {
	return layout()[0];
}

bool LineBuffer::rowAbove(Row &row) const {
	if (row.second > 0) {
		row.second--;
		return true;
	}
	if (row.first > 0) {
		row.first--;
		row.second = lineRows(row.first) - 1;
		return true;
	}
	return false;
}

bool LineBuffer::rowBelow(Row &row) const {
	if (row.second + 1 < lineRows(row.first)) {
		row.second++;
		return true;
	}
	if (row.first + 1 < lines.size()) {
		row.first++;
		row.second = 0;
		return true;
	}
	return false;
}

bool LineBuffer::rowExists(const Row &row) const {
	return row.first < lines.size() && row.second < lineRows(row.first);
}

const Cell *LineBuffer::cellAtRow(const Row &row, int col) const {
	if (col < 0 || static_cast<std::size_t>(col) >= width || !rowExists(row)) {
		return nullptr;
	}
	const std::vector<Cell> &line = lines[row.first].cells;
	std::size_t begin = segmentBegin(row.first, row.second);
	std::size_t index = begin + col;
	if (index >= segmentEnd(row.first, begin) || index >= line.size()) {
		return nullptr;
	}
	const Cell &cell = line[index];
	if (cell.keycode == 0 && cell.style == Style{} && cell.width == CellWidth::NARROW && cell.combining.empty()) {
		return nullptr;
	}
	return &cell;
}

LineBuffer::Row LineBuffer::cursorRow() const {
	return Row(cursor_line, cursorSegment());
}

LineBuffer::Row LineBuffer::clampRow(Row row) const {
	row.first = std::min(row.first, lines.size() - 1);
	row.second = std::min(row.second, lineRows(row.first) - 1);
	return row;
}

std::size_t LineBuffer::revision() const {
	return revision_count;
}

std::size_t LineBuffer::historyEpoch() const {
	return history_epoch;
}
