#include "RenderGrid.h"

#include <algorithm>
#include <string>

#include "CsiHandlers.h"
#include "ParsedAnsi.h"
#include "TokenHandlers.h"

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
	if (data.type == PtyDataType::ANSI) {
		applyAnsi(data);
		return;
	}

	auto handler = TOKEN_HANDLERS.find(data.type);
	if (handler != TOKEN_HANDLERS.end()) {
		(active->*(handler->second))(data);
	}
}

void RenderGrid::applyAnsi(const PtyData &ansi) {
	std::string str(ansi.ansicode.begin(), ansi.ansicode.end());
	ParsedAnsi parsed_ansi = parseAnsiString(str);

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

	auto handler = CSI_HANDLERS.find(parsed_ansi.mode);
	if (handler != CSI_HANDLERS.end()) {
		(active->*(handler->second))(parsed_ansi);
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
