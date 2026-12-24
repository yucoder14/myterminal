#include "widgets/terminal/core/layers/Terminal.h"

#include <cstdlib>
#include <iterator>

#include "widgets/terminal/core/parsers/Utf8Codec.h"
#include "widgets/terminal/core/values/Reports.h"

Terminal::Terminal(int rows, int cols)
: grid(rows, cols) {
}

std::string Terminal::feed(const std::vector<char> &bytes) {
	std::vector<PtyData> tokens = parser.parse(bytes);
	raw_data.insert(raw_data.end(), std::make_move_iterator(tokens.begin()), std::make_move_iterator(tokens.end()));
	grid.formatRawData(raw_data);
	viewport.update();
	return grid.takeReplies();
}

int Terminal::rows() const {
	return grid.getHeight();
}

int Terminal::cols() const {
	return grid.getWidth();
}

bool Terminal::resize(int rows, int cols) {
	if (rows == grid.getHeight() && cols == grid.getWidth()) {
		return false;
	}
	grid.resize(rows, cols);
	viewport.update();
	return true;
}

const Cell *Terminal::cellAt(int row, int col) const {
	return viewport.cellAt(row, col);
}

bool Terminal::cursor(int &row, int &col) const {
	viewport.cursor(row, col);
	return grid.cursorVisible() && row >= 0 && row < grid.getHeight();
}

std::string Terminal::typeText(char32_t c) {
	viewport.scrollToBottom();
	return Utf8Codec::encode(c);
}

std::string Terminal::typeArrow(Arrow arrow) {
	viewport.scrollToBottom();
	return arrowBytes(arrow);
}

std::string Terminal::wheel(int rows, const MousePointer &pointer) {
	std::string out;
	if (grid.mouseTracking() != MouseTracking::OFF) {
		MouseButton button = rows > 0 ? MouseButton::WHEEL_UP : MouseButton::WHEEL_DOWN;
		for (int i = 0; i < std::abs(rows); i++) {
			out += mouseReport(button, pointer, false, false);
		}
	} else if (grid.altScreenActive()) {
		std::string arrow = arrowBytes(rows > 0 ? Arrow::UP : Arrow::DOWN);
		for (int i = 0; i < std::abs(rows); i++) {
			out += arrow;
		}
	} else {
		viewport.scroll(rows);
	}
	return out;
}

bool Terminal::mouseReporting() const {
	return grid.mouseTracking() != MouseTracking::OFF;
}

std::string Terminal::mouseButton(MouseButton button, const MousePointer &pointer, bool release) {
	if (!mouseReporting()) {
		return "";
	}
	last_mouse_row = pointer.row;
	last_mouse_col = pointer.col;
	return mouseReport(button, pointer, release, false);
}

std::string Terminal::mouseMotion(MouseButton held, const MousePointer &pointer) {
	MouseTracking tracking = grid.mouseTracking();
	bool dragging = held != MouseButton::RELEASE;
	if (tracking == MouseTracking::OFF || tracking == MouseTracking::PRESS
			|| (tracking == MouseTracking::DRAG && !dragging)) {
		return "";
	}
	if (pointer.row == last_mouse_row && pointer.col == last_mouse_col) {
		return "";
	}
	last_mouse_row = pointer.row;
	last_mouse_col = pointer.col;
	return mouseReport(held, pointer, false, true);
}

std::string Terminal::focus(bool gained) {
	if (!grid.focusEvents()) {
		return "";
	}
	return std::string(gained ? FOCUS_IN : FOCUS_OUT);
}

std::string Terminal::arrowBytes(Arrow arrow) const {
	bool application = grid.appCursorKeys();
	switch (arrow) {
		case Arrow::UP:
			return std::string(application ? APP_ARROW_UP : ARROW_UP);
		case Arrow::DOWN:
			return std::string(application ? APP_ARROW_DOWN : ARROW_DOWN);
		case Arrow::RIGHT:
			return std::string(application ? APP_ARROW_RIGHT : ARROW_RIGHT);
		case Arrow::LEFT:
			return std::string(application ? APP_ARROW_LEFT : ARROW_LEFT);
	}
	return "";
}

std::string Terminal::mouseReport(MouseButton button, const MousePointer &pointer, bool release, bool motion) const {
	int code = static_cast<int>(button);
	if (release && !grid.mouseSgr()) {
		code = static_cast<int>(MouseButton::RELEASE);
	}
	if (pointer.shift) {
		code += MOUSE_SHIFT;
	}
	if (pointer.alt) {
		code += MOUSE_ALT;
	}
	if (pointer.control) {
		code += MOUSE_CONTROL;
	}
	if (motion) {
		code += MOUSE_MOTION_FLAG;
	}

	std::string out;
	if (grid.mouseSgr()) {
		out += MOUSE_SGR_PREFIX;
		out += std::to_string(code);
		out += REPLY_SEPARATOR;
		out += std::to_string(pointer.col + 1);
		out += REPLY_SEPARATOR;
		out += std::to_string(pointer.row + 1);
		out += release ? MOUSE_SGR_RELEASE : MOUSE_SGR_PRESS;
	} else {
		if (pointer.col + 1 > MOUSE_LEGACY_LAST || pointer.row + 1 > MOUSE_LEGACY_LAST) {
			return "";
		}
		out += MOUSE_LEGACY_PREFIX;
		out.push_back(static_cast<char>(MOUSE_LEGACY_OFFSET + code));
		out.push_back(static_cast<char>(MOUSE_LEGACY_OFFSET + pointer.col + 1));
		out.push_back(static_cast<char>(MOUSE_LEGACY_OFFSET + pointer.row + 1));
	}
	return out;
}
