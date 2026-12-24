#include "Screen.h"

#include <algorithm>

#include "values/Commands.h"
#include "values/Reports.h"
#include "values/Unicode.h"

/*** Construction and size ********************************************/

Screen::Screen(int rows, int cols) : numRows(std::max(1, rows)), numCols(std::max(1, cols)) {
	primary.lines.assign(numRows, Line(numCols, Cell()));
	alternate.lines.assign(numRows, Line(numCols, Cell()));
	scrollBottom = numRows - 1;
	tabStops.assign(numCols, false);
	for (int c = 0; c < numCols; c += TAB_WIDTH) tabStops[c] = true;
}

void Screen::resize(int rows, int cols) {
	rows = std::max(1, rows);
	cols = std::max(1, cols);
	if (rows == numRows && cols == numCols) return;

	resizeBuffer(primary, true, rows, cols);
	resizeBuffer(alternate, false, rows, cols);
	numRows = rows;
	numCols = cols;
	scrollTop = 0;
	scrollBottom = numRows - 1;
	tabStops.assign(numCols, false);
	for (int c = 0; c < numCols; c += TAB_WIDTH) tabStops[c] = true;
	viewOffset = std::min(viewOffset, historySize());
}

void Screen::resizeBuffer(Buffer &b, bool keepHistory, int newRows, int newCols) {
	auto fitColumns = [newCols](Line &l) {
		l.cells.resize(newCols, Cell());
		// a wide character cut in half by the new edge becomes a blank
		if (!l.cells.empty() && l.cells.back().width == 2) l.cells.back() = Cell();
	};
	for (Line &l : b.lines) fitColumns(l);

	int oldRows = static_cast<int>(b.lines.size());
	if (newRows < oldRows) {
		int excess = oldRows - newRows;
		// drop rows below the cursor first, then push rows off the top
		int below = std::min(excess, oldRows - 1 - b.row);
		b.lines.resize(oldRows - below);
		int fromTop = excess - below;
		for (int i = 0; i < fromTop; i++) {
			if (keepHistory) pushHistory(std::move(b.lines[i]));
		}
		b.lines.erase(b.lines.begin(), b.lines.begin() + fromTop);
		b.row -= fromTop;
	} else if (newRows > oldRows) {
		int grow = newRows - oldRows;
		int pull = keepHistory ? std::min<int>(grow, scrollback.size()) : 0;
		for (int i = 0; i < pull; i++) {
			Line l = std::move(scrollback.back());
			scrollback.pop_back();
			fitColumns(l);
			b.lines.insert(b.lines.begin(), std::move(l));
		}
		b.row += pull;
		b.lines.resize(newRows, Line(newCols, Cell()));
	}

	b.row = std::clamp(b.row, 0, newRows - 1);
	b.col = std::clamp(b.col, 0, newCols - 1);
	b.pendingWrap = false;
	b.saved.row = std::clamp(b.saved.row, 0, newRows - 1);
	b.saved.col = std::clamp(b.saved.col, 0, newCols - 1);
}

void Screen::pushHistory(Line &&l) {
	scrollback.push_back(std::move(l));
	if (viewOffset > 0) viewOffset++;
	if (scrollback.size() > MAX_SCROLLBACK) {
		scrollback.pop_front();
		dropped++;
	}
	viewOffset = std::min(viewOffset, historySize());
}

/*** Reading **********************************************************/

int Screen::historySize() const {
	return altActive ? 0 : static_cast<int>(scrollback.size());
}

const Line &Screen::lineAt(int absoluteRow) const {
	int history = historySize();
	if (absoluteRow < history) return scrollback[absoluteRow];
	int row = std::clamp(absoluteRow - history, 0, numRows - 1);
	return buf().lines[row];
}

const Line &Screen::visibleLine(int row) const {
	return lineAt(firstVisibleRow() + row);
}

void Screen::clearScrollback() {
	dropped += scrollback.size();
	scrollback.clear();
	viewOffset = 0;
}

void Screen::scrollView(int delta) {
	viewOffset = std::clamp(viewOffset + delta, 0, historySize());
}

std::string Screen::text(int startRow, int startCol, int endRow, int endCol) const {
	std::string out;
	int last = totalLines() - 1;
	startRow = std::clamp(startRow, 0, last);
	endRow = std::clamp(endRow, 0, last);
	for (int r = startRow; r <= endRow; r++) {
		const Line &l = lineAt(r);
		int width = static_cast<int>(l.cells.size());
		int from = r == startRow ? std::max(0, startCol) : 0;
		int to = r == endRow ? std::min(endCol, width - 1) : width - 1;

		std::string row;
		for (int c = from; c <= to; c++) {
			if (l.cells[c].width == 0) continue;
			appendUtf8(row, l.cells[c].ch);
		}
		bool continues = l.wrapped && r != endRow;
		if (!continues) {
			row.erase(row.find_last_not_of(' ') + 1);
		}
		out += row;
		if (r != endRow && !continues) out += '\n';
	}
	return out;
}

std::string Screen::rowText(int row) const {
	return text(historySize() + row, 0, historySize() + row, numCols - 1);
}

std::string Screen::takeReplies() {
	std::string out;
	out.swap(replies);
	return out;
}

bool Screen::takeTitleChanged() {
	bool changed = titleChanged;
	titleChanged = false;
	return changed;
}

bool Screen::takeBell() {
	bool rang = bellRang;
	bellRang = false;
	return rang;
}

/*** Printing *********************************************************/

Cell Screen::blankCell() const {
	// erased cells take the current background colour (xterm's "bce")
	Cell c;
	c.style.bg = pen.bg;
	return c;
}

void Screen::clearWideOverlap(int row, int col, int width) {
	std::vector<Cell> &cells = line(row).cells;
	for (int p = col; p < col + width && p < numCols; p++) {
		if (cells[p].width == 0 && p > 0 && p - 1 < col) {
			cells[p - 1] = blankCell();
		}
		if (cells[p].width == 2 && p + 1 < numCols && p + 1 >= col + width) {
			cells[p + 1] = blankCell();
		}
	}
}

void Screen::print(char32_t c) {
	bool graphics = shiftedOut ? g1Graphics : g0Graphics;
	if (graphics && c >= DEC_GRAPHICS_FIRST && c < DEC_GRAPHICS_FIRST + DEC_GRAPHICS.size()) {
		c = DEC_GRAPHICS[c - DEC_GRAPHICS_FIRST];
	}

	int width = charWidth(c);
	if (width == 0) return;
	if (width == 2 && numCols < 2) width = 1;

	Buffer &b = buf();
	if (b.pendingWrap && autowrap) {
		line(b.row).wrapped = true;
		carriageReturn();
		lineFeed();
	}
	if (width == 2 && b.col == numCols - 1) {
		if (!autowrap) return;
		line(b.row).cells[b.col] = blankCell();
		line(b.row).wrapped = true;
		carriageReturn();
		lineFeed();
	}
	if (insertMode) insertChars(width);

	clearWideOverlap(b.row, b.col, width);
	std::vector<Cell> &cells = line(b.row).cells;
	cells[b.col] = Cell{c, pen, static_cast<uint8_t>(width)};
	if (width == 2) cells[b.col + 1] = Cell{BLANK_CHAR, pen, 0};
	lastPrinted = c;

	if (b.col + width >= numCols) {
		b.col = numCols - 1;
		b.pendingWrap = autowrap;
	} else {
		b.col += width;
	}
}

void Screen::control(char c) {
	Buffer &b = buf();
	switch (c) {
		case BELL_CHAR:
			bellRang = true;
			break;
		case BACKSPACE_CHAR:
			if (b.col > 0) b.col--;
			b.pendingWrap = false;
			break;
		case TAB_CHAR:
			tabForward(1);
			break;
		case NEWLINE_CHAR:
		case VTAB_CHAR:
		case FORMFEED_CHAR:
			lineFeed();
			if (newlineMode) carriageReturn();
			break;
		case CARRIAGE_CHAR:
			carriageReturn();
			break;
		case SHIFT_OUT_CHAR:
			shiftedOut = true;
			break;
		case SHIFT_IN_CHAR:
			shiftedOut = false;
			break;
		default:
			break;
	}
}

/*** Cursor movement **************************************************/

void Screen::setCursor(int row, int col) {
	Buffer &b = buf();
	b.row = std::clamp(row, 0, numRows - 1);
	b.col = std::clamp(col, 0, numCols - 1);
	b.pendingWrap = false;
}

// relative movement: stays inside the scroll region when it starts there
void Screen::moveCursorClamped(int row, int col) {
	const Buffer &b = buf();
	int top = 0, bottom = numRows - 1;
	if (b.row >= scrollTop && b.row <= scrollBottom) {
		top = scrollTop;
		bottom = scrollBottom;
	}
	setCursor(std::clamp(row, top, bottom), col);
}

// absolute positioning (CUP, VPA): relative to the scroll region in origin mode
void Screen::cursorPosition(int row, int col) {
	if (originMode) {
		setCursor(std::clamp(row + scrollTop, scrollTop, scrollBottom), col);
	} else {
		setCursor(row, col);
	}
}

void Screen::carriageReturn() {
	buf().col = 0;
	buf().pendingWrap = false;
}

void Screen::lineFeed() {
	Buffer &b = buf();
	b.pendingWrap = false;
	if (b.row == scrollBottom) {
		scrollUp(1);
	} else if (b.row < numRows - 1) {
		b.row++;
	}
}

void Screen::reverseIndex() {
	Buffer &b = buf();
	b.pendingWrap = false;
	if (b.row == scrollTop) {
		scrollDown(1);
	} else if (b.row > 0) {
		b.row--;
	}
}

void Screen::tabForward(int n) {
	Buffer &b = buf();
	for (int i = 0; i < n && b.col < numCols - 1; i++) {
		do {
			b.col++;
		} while (b.col < numCols - 1 && !tabStops[b.col]);
	}
	b.pendingWrap = false;
}

void Screen::tabBack(int n) {
	Buffer &b = buf();
	for (int i = 0; i < n && b.col > 0; i++) {
		do {
			b.col--;
		} while (b.col > 0 && !tabStops[b.col]);
	}
	b.pendingWrap = false;
}

/*** Scrolling and erasing ********************************************/

void Screen::scrollUp(int n) {
	std::vector<Line> &lines = buf().lines;
	n = std::clamp(n, 0, scrollBottom - scrollTop + 1);
	for (int i = 0; i < n; i++) {
		Line top = std::move(lines[scrollTop]);
		lines.erase(lines.begin() + scrollTop);
		lines.insert(lines.begin() + scrollBottom, Line(numCols, blankCell()));
		// only rows leaving the top of the whole primary screen are kept
		if (!altActive && scrollTop == 0) pushHistory(std::move(top));
	}
}

void Screen::scrollDown(int n) {
	std::vector<Line> &lines = buf().lines;
	n = std::clamp(n, 0, scrollBottom - scrollTop + 1);
	for (int i = 0; i < n; i++) {
		lines.erase(lines.begin() + scrollBottom);
		lines.insert(lines.begin() + scrollTop, Line(numCols, blankCell()));
	}
}

// erase columns [from, to) of a row
void Screen::eraseCells(int row, int from, int to) {
	from = std::clamp(from, 0, numCols);
	to = std::clamp(to, 0, numCols);
	if (from >= to) return;
	clearWideOverlap(row, from, to - from);
	std::vector<Cell> &cells = line(row).cells;
	std::fill(cells.begin() + from, cells.begin() + to, blankCell());
	if (to == numCols) line(row).wrapped = false;
}

void Screen::eraseDisplay(int mode) {
	const Buffer &b = buf();
	switch (static_cast<EraseMode>(mode)) {
		case EraseMode::TO_END:
			eraseCells(b.row, b.col, numCols);
			for (int r = b.row + 1; r < numRows; r++) eraseCells(r, 0, numCols);
			break;
		case EraseMode::TO_START:
			for (int r = 0; r < b.row; r++) eraseCells(r, 0, numCols);
			eraseCells(b.row, 0, b.col + 1);
			break;
		case EraseMode::ALL:
			for (int r = 0; r < numRows; r++) eraseCells(r, 0, numCols);
			break;
		case EraseMode::SCROLLBACK:
			clearScrollback();
			break;
		default:
			break;
	}
}

void Screen::eraseLine(int mode) {
	const Buffer &b = buf();
	switch (static_cast<EraseMode>(mode)) {
		case EraseMode::TO_END:
			eraseCells(b.row, b.col, numCols);
			break;
		case EraseMode::TO_START:
			eraseCells(b.row, 0, b.col + 1);
			break;
		case EraseMode::ALL:
			eraseCells(b.row, 0, numCols);
			break;
		default:
			break;
	}
}

void Screen::insertChars(int n) {
	Buffer &b = buf();
	std::vector<Cell> &cells = line(b.row).cells;
	n = std::clamp(n, 0, numCols - b.col);
	clearWideOverlap(b.row, b.col, 1);
	cells.insert(cells.begin() + b.col, n, blankCell());
	cells.resize(numCols);
	if (cells.back().width == 2) cells.back() = blankCell();
	b.pendingWrap = false;
}

void Screen::deleteChars(int n) {
	Buffer &b = buf();
	std::vector<Cell> &cells = line(b.row).cells;
	n = std::clamp(n, 0, numCols - b.col);
	clearWideOverlap(b.row, b.col, n);
	cells.erase(cells.begin() + b.col, cells.begin() + b.col + n);
	cells.resize(numCols, blankCell());
	if (cells[b.col].width == 0) cells[b.col] = blankCell();
	b.pendingWrap = false;
}

void Screen::insertLines(int n) {
	Buffer &b = buf();
	if (b.row < scrollTop || b.row > scrollBottom) return;
	int savedTop = scrollTop;
	scrollTop = b.row;
	scrollDown(n);
	scrollTop = savedTop;
	carriageReturn();
}

void Screen::deleteLines(int n) {
	Buffer &b = buf();
	if (b.row < scrollTop || b.row > scrollBottom) return;
	// like scrollUp from the cursor row, but deleted rows never become history
	std::vector<Line> &lines = b.lines;
	n = std::clamp(n, 0, scrollBottom - b.row + 1);
	for (int i = 0; i < n; i++) {
		lines.erase(lines.begin() + b.row);
		lines.insert(lines.begin() + scrollBottom, Line(numCols, blankCell()));
	}
	carriageReturn();
}

/*** Escape sequences *************************************************/

void Screen::escape(const std::string &intermediates, char final) {
	if (!intermediates.empty()) {
		char kind = intermediates[0];
		if (kind == DESIGNATE_G0) {
			g0Graphics = final == CHARSET_DEC_GRAPHICS;
		} else if (kind == DESIGNATE_G1) {
			g1Graphics = final == CHARSET_DEC_GRAPHICS;
		} else if (kind == DEC_LINE_INTERMEDIATE && final == DEC_ALIGNMENT_TEST) {
			for (Line &l : buf().lines) {
				std::fill(l.cells.begin(), l.cells.end(), Cell{ALIGNMENT_FILL, Style(), 1});
			}
			setCursor(0, 0);
		}
		return;
	}

	switch (static_cast<EscapeCommand>(final)) {
		case EscapeCommand::SAVE_CURSOR:
			saveCursor();
			break;
		case EscapeCommand::RESTORE_CURSOR:
			restoreCursor();
			break;
		case EscapeCommand::INDEX:
			lineFeed();
			break;
		case EscapeCommand::NEXT_LINE:
			carriageReturn();
			lineFeed();
			break;
		case EscapeCommand::TAB_SET:
			tabStops[buf().col] = true;
			break;
		case EscapeCommand::REVERSE_INDEX:
			reverseIndex();
			break;
		case EscapeCommand::FULL_RESET:
			fullReset();
			break;
		case EscapeCommand::KEYPAD_APPLICATION:
			appKeypad = true;
			break;
		case EscapeCommand::KEYPAD_NUMERIC:
			appKeypad = false;
			break;
		default:
			break;
	}
}

void Screen::osc(const std::string &text) {
	size_t semi = text.find(';');
	if (semi == std::string::npos) return;
	int command = 0;
	for (size_t i = 0; i < semi; i++) {
		if (text[i] < '0' || text[i] > '9') return;
		command = command * 10 + (text[i] - '0');
	}
	std::string value = text.substr(semi + 1);

	if (command == OSC_ICON_AND_TITLE || command == OSC_TITLE) {
		windowTitle = value;
		titleChanged = true;
	} else if ((command == OSC_FOREGROUND || command == OSC_BACKGROUND) && value == OSC_QUERY) {
		Rgb c = command == OSC_FOREGROUND ? DEFAULT_FOREGROUND : DEFAULT_BACKGROUND;
		auto hex = [](uint8_t v) {
			const std::string digits = "0123456789abcdef";
			std::string h;
			h += digits[v >> 4];
			h += digits[v & 0xF];
			return h + h;
		};
		replies += "\x1b]" + std::to_string(command) + ";rgb:" + hex(c.r) + "/" + hex(c.g) +
			"/" + hex(c.b) + "\x1b\\";
	}
}

void Screen::csi(const CsiSequence &seq) {
	if (seq.prefix == PREFIX_PRIVATE && seq.intermediates.empty()) {
		bool set = seq.final == static_cast<char>(CsiCommand::SET_MODE);
		bool reset = seq.final == static_cast<char>(CsiCommand::RESET_MODE);
		if (set || reset) {
			for (const auto &group : seq.params) {
				if (!group.empty()) setPrivateMode(group[0], set);
			}
		} else if (seq.final == static_cast<char>(CsiCommand::ERASE_DISPLAY)) {
			eraseDisplay(seq.arg(0, 0));
		} else if (seq.final == static_cast<char>(CsiCommand::ERASE_LINE)) {
			eraseLine(seq.arg(0, 0));
		} else if (seq.final == static_cast<char>(CsiCommand::DEVICE_STATUS) &&
				seq.arg(0, 0) == DSR_CURSOR_POSITION) {
			replies += "\x1b[?" + std::to_string(buf().row + 1) + ";" +
				std::to_string(buf().col + 1) + "R";
		}
		return;
	}
	if (seq.intermediates == REQUEST_MODE_INTERMEDIATE && seq.final == FINAL_REQUEST_MODE) {
		int mode = seq.arg(0, 0);
		int value = MODE_NOT_RECOGNIZED;
		if (seq.prefix == PREFIX_PRIVATE) {
			value = privateModeValue(mode);
		} else if (mode == ANSI_INSERT_MODE) {
			value = insertMode ? MODE_SET : MODE_RESET;
		} else if (mode == ANSI_NEWLINE_MODE) {
			value = newlineMode ? MODE_SET : MODE_RESET;
		}
		replies += std::string("\x1b[") + (seq.prefix == PREFIX_PRIVATE ? "?" : "") +
			std::to_string(mode) + ";" + std::to_string(value) + "$y";
		return;
	}
	if (seq.prefix == PREFIX_GREATER) {
		if (seq.final == static_cast<char>(CsiCommand::DEVICE_ATTRIBUTES)) {
			replies += SECONDARY_ATTRIBUTES_REPLY;
		} else if (seq.final == FINAL_XTVERSION) {
			replies += "\x1bP>|myterminal\x1b\\";
		}
		return;
	}
	if (seq.prefix != 0) return; // other prefixed sequences (kitty keys, modifyOtherKeys)

	if (!seq.intermediates.empty()) {
		if (seq.intermediates == CURSOR_STYLE_INTERMEDIATE && seq.final == FINAL_SET_CURSOR_STYLE) {
			int style = seq.arg(0, 0);
			shape = style >= CURSOR_STYLE_BAR_FIRST ? CursorShape::BAR
				: style >= CURSOR_STYLE_UNDERLINE_FIRST ? CursorShape::UNDERLINE
				: CursorShape::BLOCK;
		} else if (seq.intermediates == SOFT_RESET_INTERMEDIATE && seq.final == FINAL_SOFT_RESET) {
			softReset();
		}
		return;
	}

	Buffer &b = buf();
	switch (static_cast<CsiCommand>(seq.final)) {
		case CsiCommand::INSERT_CHARS:
			insertChars(seq.count());
			break;
		case CsiCommand::CURSOR_UP:
			moveCursorClamped(b.row - seq.count(), b.col);
			break;
		case CsiCommand::CURSOR_DOWN:
			moveCursorClamped(b.row + seq.count(), b.col);
			break;
		case CsiCommand::CURSOR_FORWARD:
		case CsiCommand::COLUMN_RELATIVE:
			setCursor(b.row, b.col + seq.count());
			break;
		case CsiCommand::CURSOR_BACK:
			setCursor(b.row, b.col - seq.count());
			break;
		case CsiCommand::NEXT_LINE:
			moveCursorClamped(b.row + seq.count(), 0);
			break;
		case CsiCommand::PREVIOUS_LINE:
			moveCursorClamped(b.row - seq.count(), 0);
			break;
		case CsiCommand::COLUMN_ABSOLUTE:
		case CsiCommand::COLUMN_ABSOLUTE_ALT:
			setCursor(b.row, seq.count() - 1);
			break;
		case CsiCommand::CURSOR_POSITION:
		case CsiCommand::CURSOR_POSITION_ALT:
			cursorPosition(seq.count(0) - 1, seq.count(1) - 1);
			break;
		case CsiCommand::TAB_FORWARD:
			tabForward(seq.count());
			break;
		case CsiCommand::ERASE_DISPLAY:
			eraseDisplay(seq.arg(0, 0));
			break;
		case CsiCommand::ERASE_LINE:
			eraseLine(seq.arg(0, 0));
			break;
		case CsiCommand::INSERT_LINES:
			insertLines(seq.count());
			break;
		case CsiCommand::DELETE_LINES:
			deleteLines(seq.count());
			break;
		case CsiCommand::DELETE_CHARS:
			deleteChars(seq.count());
			break;
		case CsiCommand::SCROLL_UP:
			scrollUp(seq.count());
			break;
		case CsiCommand::SCROLL_DOWN:
			if (seq.params.size() <= 1) scrollDown(seq.count());
			break;
		case CsiCommand::ERASE_CHARS:
			eraseCells(b.row, b.col, b.col + seq.count());
			b.pendingWrap = false;
			break;
		case CsiCommand::TAB_BACK:
			tabBack(seq.count());
			break;
		case CsiCommand::REPEAT_CHAR:
			for (int i = 0, n = std::min(seq.count(), numRows * numCols); i < n; i++) {
				print(lastPrinted);
			}
			break;
		case CsiCommand::DEVICE_ATTRIBUTES:
			if (seq.arg(0, 0) == 0) replies += PRIMARY_ATTRIBUTES_REPLY;
			break;
		case CsiCommand::ROW_ABSOLUTE:
			cursorPosition(seq.count() - 1, b.col);
			break;
		case CsiCommand::ROW_RELATIVE:
			setCursor(b.row + seq.count(), b.col);
			break;
		case CsiCommand::TAB_CLEAR:
			if (seq.arg(0, 0) == TAB_CLEAR_CURRENT) {
				tabStops[b.col] = false;
			} else if (seq.arg(0, 0) == TAB_CLEAR_ALL) {
				std::fill(tabStops.begin(), tabStops.end(), false);
			}
			break;
		case CsiCommand::SET_MODE:
			setMode(seq, true);
			break;
		case CsiCommand::RESET_MODE:
			setMode(seq, false);
			break;
		case CsiCommand::SELECT_GRAPHIC_RENDITION:
			selectGraphicRendition(seq);
			break;
		case CsiCommand::DEVICE_STATUS:
			deviceStatus(seq);
			break;
		case CsiCommand::SET_MARGINS:
			setMargins(seq);
			break;
		case CsiCommand::SAVE_CURSOR:
			saveCursor();
			break;
		case CsiCommand::RESTORE_CURSOR:
			restoreCursor();
			break;
		case CsiCommand::WINDOW_OPS:
			if (seq.arg(0, 0) == WINDOW_REPORT_TEXT_SIZE) {
				replies += "\x1b[8;" + std::to_string(numRows) + ";" + std::to_string(numCols) + "t";
			}
			break;
		default:
			break;
	}
}

/*** CSI helpers ******************************************************/

void Screen::selectGraphicRendition(const CsiSequence &seq) {
	if (seq.params.empty()) {
		pen = Style();
		return;
	}

	// reads an extended colour starting after params[i]; returns params used
	auto extendedColor = [&seq](size_t i, Color &out) -> size_t {
		const std::vector<int> &group = seq.params[i];
		if (group.size() > 1) {
			// colon form: 38:5:n or 38:2:[colourspace:]r:g:b
			if (group[1] == SGR_COLOR_INDEXED && group.size() >= 3) {
				out = Color::indexed(std::clamp(group[2], 0, 255));
			} else if (group[1] == SGR_COLOR_RGB && group.size() >= 5) {
				size_t base = group.size() >= 6 ? 3 : 2;
				out = Color::direct(std::clamp(group[base], 0, 255),
					std::clamp(group[base + 1], 0, 255), std::clamp(group[base + 2], 0, 255));
			}
			return 0;
		}
		int kind = seq.arg(i + 1, 0);
		if (kind == SGR_COLOR_INDEXED) {
			out = Color::indexed(std::clamp(seq.arg(i + 2, 0), 0, 255));
			return 2;
		}
		if (kind == SGR_COLOR_RGB) {
			out = Color::direct(std::clamp(seq.arg(i + 2, 0), 0, 255),
				std::clamp(seq.arg(i + 3, 0), 0, 255), std::clamp(seq.arg(i + 4, 0), 0, 255));
			return 4;
		}
		return 0;
	};

	for (size_t i = 0; i < seq.params.size(); i++) {
		int p = seq.arg(i, 0);
		if (p >= SGR_FOREGROUND_FIRST && p < SGR_FOREGROUND_FIRST + SGR_COLOR_RUN) {
			pen.fg = Color::indexed(p - SGR_FOREGROUND_FIRST);
			continue;
		}
		if (p >= SGR_BACKGROUND_FIRST && p < SGR_BACKGROUND_FIRST + SGR_COLOR_RUN) {
			pen.bg = Color::indexed(p - SGR_BACKGROUND_FIRST);
			continue;
		}
		if (p >= SGR_BRIGHT_FOREGROUND_FIRST && p < SGR_BRIGHT_FOREGROUND_FIRST + SGR_COLOR_RUN) {
			pen.fg = Color::indexed(p - SGR_BRIGHT_FOREGROUND_FIRST + SGR_COLOR_RUN);
			continue;
		}
		if (p >= SGR_BRIGHT_BACKGROUND_FIRST && p < SGR_BRIGHT_BACKGROUND_FIRST + SGR_COLOR_RUN) {
			pen.bg = Color::indexed(p - SGR_BRIGHT_BACKGROUND_FIRST + SGR_COLOR_RUN);
			continue;
		}

		switch (static_cast<Sgr>(p)) {
			case Sgr::RESET:
				pen = Style();
				break;
			case Sgr::BOLD:
				pen.attrs |= ATTR_BOLD;
				break;
			case Sgr::DIM:
				pen.attrs |= ATTR_DIM;
				break;
			case Sgr::ITALIC:
				pen.attrs |= ATTR_ITALIC;
				break;
			case Sgr::UNDERLINE: {
				// 4:0 turns underline off; the other 4:n styles all draw one line
				bool off = seq.params[i].size() > 1 && seq.params[i][1] == 0;
				pen.attrs = off ? pen.attrs & ~ATTR_UNDERLINE : pen.attrs | ATTR_UNDERLINE;
				break;
			}
			case Sgr::SLOW_BLINK:
			case Sgr::RAPID_BLINK:
				pen.attrs |= ATTR_BLINK;
				break;
			case Sgr::INVERSE:
				pen.attrs |= ATTR_INVERSE;
				break;
			case Sgr::HIDDEN:
				pen.attrs |= ATTR_HIDDEN;
				break;
			case Sgr::STRIKE:
				pen.attrs |= ATTR_STRIKE;
				break;
			case Sgr::DOUBLE_UNDERLINE:
				pen.attrs |= ATTR_UNDERLINE;
				break;
			case Sgr::NORMAL_INTENSITY:
				pen.attrs &= ~(ATTR_BOLD | ATTR_DIM);
				break;
			case Sgr::NO_ITALIC:
				pen.attrs &= ~ATTR_ITALIC;
				break;
			case Sgr::NO_UNDERLINE:
				pen.attrs &= ~ATTR_UNDERLINE;
				break;
			case Sgr::NO_BLINK:
				pen.attrs &= ~ATTR_BLINK;
				break;
			case Sgr::NO_INVERSE:
				pen.attrs &= ~ATTR_INVERSE;
				break;
			case Sgr::NO_HIDDEN:
				pen.attrs &= ~ATTR_HIDDEN;
				break;
			case Sgr::NO_STRIKE:
				pen.attrs &= ~ATTR_STRIKE;
				break;
			case Sgr::EXTENDED_FOREGROUND:
				i += extendedColor(i, pen.fg);
				break;
			case Sgr::DEFAULT_FOREGROUND:
				pen.fg = Color();
				break;
			case Sgr::EXTENDED_BACKGROUND:
				i += extendedColor(i, pen.bg);
				break;
			case Sgr::DEFAULT_BACKGROUND:
				pen.bg = Color();
				break;
			case Sgr::EXTENDED_UNDERLINE: {
				Color ignored;
				i += extendedColor(i, ignored);
				break;
			}
			default:
				break;
		}
	}
}

void Screen::setMode(const CsiSequence &seq, bool on) {
	for (size_t i = 0; i < seq.params.size(); i++) {
		int mode = seq.arg(i, 0);
		if (mode == ANSI_INSERT_MODE) insertMode = on;
		else if (mode == ANSI_NEWLINE_MODE) newlineMode = on;
	}
}

void Screen::setPrivateMode(int mode, bool on) {
	switch (static_cast<PrivateMode>(mode)) {
		case PrivateMode::APP_CURSOR_KEYS:
			appCursor = on;
			break;
		case PrivateMode::ORIGIN:
			originMode = on;
			cursorPosition(0, 0);
			break;
		case PrivateMode::AUTOWRAP:
			autowrap = on;
			buf().pendingWrap = false;
			break;
		case PrivateMode::CURSOR_VISIBLE:
			showCursor = on;
			break;
		case PrivateMode::MOUSE_X10:
		case PrivateMode::MOUSE_CLICKS:
			mouse = on ? MouseTracking::CLICKS : MouseTracking::OFF;
			break;
		case PrivateMode::MOUSE_DRAG:
			mouse = on ? MouseTracking::DRAG : MouseTracking::OFF;
			break;
		case PrivateMode::MOUSE_MOTION:
			mouse = on ? MouseTracking::MOTION : MouseTracking::OFF;
			break;
		case PrivateMode::FOCUS_EVENTS:
			reportFocus = on;
			break;
		case PrivateMode::MOUSE_SGR:
			sgrMouse = on;
			break;
		case PrivateMode::ALT_SCROLL:
			altScroll = on;
			break;
		case PrivateMode::ALT_SCREEN:
			switchScreen(on, false);
			break;
		case PrivateMode::ALT_SCREEN_CLEAR:
			switchScreen(on, true);
			break;
		case PrivateMode::SAVE_CURSOR:
			on ? saveCursor() : restoreCursor();
			break;
		case PrivateMode::ALT_SCREEN_SAVE_CURSOR:
			if (on) {
				saveCursor();
				switchScreen(true, true);
			} else {
				switchScreen(false, false);
				restoreCursor();
			}
			break;
		case PrivateMode::BRACKETED_PASTE:
			pasteBrackets = on;
			break;
		case PrivateMode::SYNCHRONIZED_OUTPUT:
			syncOutput = on;
			break;
		default:
			break;
	}
}

int Screen::privateModeValue(int mode) const {
	auto value = [](bool on) { return on ? MODE_SET : MODE_RESET; };
	switch (static_cast<PrivateMode>(mode)) {
		case PrivateMode::APP_CURSOR_KEYS: return value(appCursor);
		case PrivateMode::ORIGIN: return value(originMode);
		case PrivateMode::AUTOWRAP: return value(autowrap);
		case PrivateMode::CURSOR_VISIBLE: return value(showCursor);
		case PrivateMode::MOUSE_CLICKS: return value(mouse == MouseTracking::CLICKS);
		case PrivateMode::MOUSE_DRAG: return value(mouse == MouseTracking::DRAG);
		case PrivateMode::MOUSE_MOTION: return value(mouse == MouseTracking::MOTION);
		case PrivateMode::FOCUS_EVENTS: return value(reportFocus);
		case PrivateMode::MOUSE_SGR: return value(sgrMouse);
		case PrivateMode::ALT_SCROLL: return value(altScroll);
		case PrivateMode::ALT_SCREEN:
		case PrivateMode::ALT_SCREEN_CLEAR:
		case PrivateMode::ALT_SCREEN_SAVE_CURSOR: return value(altActive);
		case PrivateMode::BRACKETED_PASTE: return value(pasteBrackets);
		case PrivateMode::SYNCHRONIZED_OUTPUT: return value(syncOutput);
		default: return MODE_NOT_RECOGNIZED;
	}
}

void Screen::deviceStatus(const CsiSequence &seq) {
	int report = seq.arg(0, 0);
	if (report == DSR_STATUS) {
		replies += STATUS_OK_REPLY;
	} else if (report == DSR_CURSOR_POSITION) {
		int row = buf().row - (originMode ? scrollTop : 0);
		replies += "\x1b[" + std::to_string(row + 1) + ";" + std::to_string(buf().col + 1) + "R";
	}
}

void Screen::setMargins(const CsiSequence &seq) {
	int top = seq.count(0) - 1;
	int bottom = seq.arg(1, numRows);
	bottom = (bottom == 0 ? numRows : std::min(bottom, numRows)) - 1;
	if (top >= bottom) return;
	scrollTop = top;
	scrollBottom = bottom;
	cursorPosition(0, 0);
}

void Screen::saveCursor() {
	Buffer &b = buf();
	b.saved = {b.row, b.col, pen, originMode, g0Graphics};
}

void Screen::restoreCursor() {
	Buffer &b = buf();
	pen = b.saved.pen;
	originMode = b.saved.originMode;
	g0Graphics = b.saved.g0Graphics;
	setCursor(b.saved.row, b.saved.col);
}

void Screen::switchScreen(bool alternateOn, bool clear) {
	if (alternateOn == altActive) return;
	altActive = alternateOn;
	viewOffset = 0;
	if (altActive && clear) {
		for (Line &l : alternate.lines) l = Line(numCols, Cell());
	}
	scrollTop = 0;
	scrollBottom = numRows - 1;
}

void Screen::softReset() {
	pen = Style();
	showCursor = true;
	originMode = false;
	autowrap = true;
	insertMode = false;
	appCursor = false;
	appKeypad = false;
	scrollTop = 0;
	scrollBottom = numRows - 1;
	g0Graphics = g1Graphics = shiftedOut = false;
	primary.saved = alternate.saved = SavedCursor();
}

void Screen::fullReset() {
	switchScreen(false, false);
	softReset();
	for (Line &l : primary.lines) l = Line(numCols, Cell());
	setCursor(0, 0);
	clearScrollback();
	newlineMode = false;
	pasteBrackets = false;
	reportFocus = false;
	syncOutput = false;
	sgrMouse = false;
	mouse = MouseTracking::OFF;
	shape = CursorShape::BLOCK;
	tabStops.assign(numCols, false);
	for (int c = 0; c < numCols; c += TAB_WIDTH) tabStops[c] = true;
}
