#include "layers/RenderGrid.h"

#include <algorithm>

#include "layers/CsiHandlers.h"
#include "layers/TokenHandlers.h"
#include "parsers/ParsedAnsi.h"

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

void RenderGrid::viewCursor(int &row, int &col) const {
	if (active == &main_screen) {
		main_screen.viewCursor(row, col);
	} else {
		active->cursor(row, col);
	}
}

bool RenderGrid::altScreenActive() const {
	return active == &alt_screen;
}

bool RenderGrid::appCursorKeys() const {
	return app_cursor_keys;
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

void RenderGrid::scrollView(int rows) {
	if (active == &main_screen) {
		main_screen.scrollView(rows);
	}
}

void RenderGrid::scrollViewToBottom() {
	if (active == &main_screen) {
		main_screen.scrollViewToBottom();
	}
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
	ParsedAnsi parsed_ansi(ansi.ansicode);

	if (parsed_ansi.isPrivate()) {
		for (int mode_arg : parsed_ansi.args()) {
			if (parsed_ansi.mode() == 'h') {
				setPrivateMode(static_cast<PrivateMode>(mode_arg));
			} else if (parsed_ansi.mode() == 'l') {
				unsetPrivateMode(static_cast<PrivateMode>(mode_arg));
			}
		}
		return;
	}

	auto handler = CSI_HANDLERS.find(parsed_ansi.mode());
	if (handler != CSI_HANDLERS.end()) {
		(active->*(handler->second))(parsed_ansi);
	}
}

void RenderGrid::setPrivateMode(PrivateMode mode) {
	switch (mode) {
		case PrivateMode::APP_CURSOR_KEYS:
			app_cursor_keys = true;
			break;
		case PrivateMode::ALT_SCREEN:
		case PrivateMode::ALT_SCREEN_CLEAR:
		case PrivateMode::ALT_SCREEN_SAVE_CURSOR:
			if (active != &alt_screen) {
				main_screen.scrollViewToBottom();
				active = &alt_screen;
				alt_screen.eraseInDisplay(EraseMode::ALL);
				alt_screen.moveCursor(0, 0);
			}
			break;
		default:
			break;
	}
}

void RenderGrid::unsetPrivateMode(PrivateMode mode) {
	switch (mode) {
		case PrivateMode::APP_CURSOR_KEYS:
			app_cursor_keys = false;
			break;
		case PrivateMode::ALT_SCREEN:
		case PrivateMode::ALT_SCREEN_CLEAR:
		case PrivateMode::ALT_SCREEN_SAVE_CURSOR:
			active = &main_screen;
			break;
		default:
			break;
	}
}
