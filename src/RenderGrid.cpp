#include "RenderGrid.h"

#include <algorithm>
#include <cstddef>
#include <string>

#include "ParsedAnsi.h"

RenderGrid::RenderGrid(int rows, int cols)
: main_screen(rows, cols), alt_screen(rows, cols), active(&main_screen),
  height(std::max(1, rows)), width(std::max(1, cols)) {
}

int RenderGrid::getHeight() const {
	return height;
}

int RenderGrid::getWidth() const {
	return width;
}

const Screen &RenderGrid::getActiveScreen() const {
	return *active;
}

void RenderGrid::formatRawData(std::deque<PtyData> &queue) {
	while (!queue.empty()) {
		applyToken(queue.front());
		queue.pop_front();
	}
}

void RenderGrid::resize(int rows, int cols) {
	height = std::max(1, rows);
	width = std::max(1, cols);

	main_screen.resize(height, width);
	alt_screen.resize(height, width);
}

void RenderGrid::applyToken(const PtyData &data) {
	switch (data.type) {
		case PtyDataType::PRINTABLE:
			active->putChar(data.keycode);
			break;
		case PtyDataType::BACKSPACE:
			active->backspace();
			break;
		case PtyDataType::TAB:
			tab();
			break;
		case PtyDataType::BELL:
			break;
		case PtyDataType::CARRIAGE:
			active->carriageReturn();
			break;
		case PtyDataType::NEWLINE:
			active->lineFeed();
			break;
		case PtyDataType::ESCAPE:
			break;
		case PtyDataType::ANSI:
			applyAnsi(data);
			break;
	}
}

void RenderGrid::tab() {
	int row, col;
	active->cursor(row, col);
	active->moveCursor(row, std::min(width - 1, (col / 8 + 1) * 8));
}

void RenderGrid::applyAnsi(const PtyData &ansi) {
	std::string str(ansi.ansicode.begin(), ansi.ansicode.end());
	ParsedAnsi parsed_ansi = parseAnsiString(str);

	auto arg = [&parsed_ansi](std::size_t index, int fallback) {
		return index < parsed_ansi.args.size() ? parsed_ansi.args[index] : fallback;
	};

	if (parsed_ansi.private_mode) {
		for (int mode_arg : parsed_ansi.args) {
			if (parsed_ansi.mode == 'h') {
				setPrivateMode(mode_arg);
			} else if (parsed_ansi.mode == 'l') {
				unsetPrivateMode(mode_arg);
			}
		}
		return;
	}

	int count = std::max(1, arg(0, 1));
	int row, col;
	active->cursor(row, col);

	switch (parsed_ansi.mode) {
		case 'A':
			active->moveCursor(row - count, col);
			break;
		case 'B':
			active->moveCursor(row + count, col);
			break;
		case 'C':
			active->moveCursor(row, col + count);
			break;
		case 'D':
			active->moveCursor(row, col - count);
			break;
		case 'G':
			active->moveCursor(row, std::max(1, arg(0, 1)) - 1);
			break;
		case 'd':
			active->moveCursor(std::max(1, arg(0, 1)) - 1, col);
			break;
		case 'H':
		case 'f':
			active->moveCursor(std::max(1, arg(0, 1)) - 1, std::max(1, arg(1, 1)) - 1);
			break;
		case 'J':
			active->eraseInDisplay(arg(0, 0));
			break;
		case 'K':
			active->eraseInLine(arg(0, 0));
			break;
		case 'P':
			active->deleteChars(count);
			break;
		default:
			break;
	}
}

void RenderGrid::setPrivateMode(int arg) {
	switch (arg) {
		case 47:
		case 1047:
		case 1049:
			if (active != &alt_screen) {
				active = &alt_screen;
				alt_screen.eraseInDisplay(2);
				alt_screen.moveCursor(0, 0);
			}
			break;
		default:
			break;
	}
}

void RenderGrid::unsetPrivateMode(int arg) {
	switch (arg) {
		case 47:
		case 1047:
		case 1049:
			active = &main_screen;
			break;
		default:
			break;
	}
}
