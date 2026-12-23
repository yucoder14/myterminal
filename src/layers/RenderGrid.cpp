#include "layers/RenderGrid.h"

#include <algorithm>
#include <string>

#include "layers/Handlers.h"
#include "parsers/ParsedAnsi.h"
#include "values/Commands.h"
#include "values/Reports.h"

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

bool RenderGrid::cursorVisible() const {
	return cursor_visible;
}

MouseTracking RenderGrid::mouseTracking() const {
	return mouse_tracking;
}

bool RenderGrid::mouseSgr() const {
	return mouse_sgr;
}

bool RenderGrid::focusEvents() const {
	return focus_events;
}

std::string RenderGrid::takeReplies() {
	std::string taken;
	taken.swap(replies);
	return taken;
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

	if (data.type == PtyDataType::ESCAPE) {
		saveOrRestorePen(data);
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

	if (parsed_ansi.hasIntermediate() || answerRequest(parsed_ansi) || parsed_ansi.hasPrefix()) {
		return;
	}

	if (parsed_ansi.mode() == 'm') {
		pen.selectGraphicRendition(parsed_ansi);
		applyPen();
		return;
	}

	auto handler = CSI_HANDLERS.find(parsed_ansi.mode());
	if (handler != CSI_HANDLERS.end()) {
		(active->*(handler->second))(parsed_ansi);
	}
}

bool RenderGrid::answerRequest(const ParsedAnsi &csi) {
	if (csi.mode() == DEVICE_STATUS_REQUEST && !csi.hasPrefix()) {
		reportStatus(csi);
		return true;
	}
	if (csi.mode() == DEVICE_ATTRIBUTES_REQUEST) {
		reportAttributes(csi);
		return true;
	}
	return false;
}

void RenderGrid::reportStatus(const ParsedAnsi &csi) {
	switch (static_cast<DeviceReport>(csi.arg(0, 0))) {
		case DeviceReport::STATUS:
			replies += STATUS_OK_REPLY;
			break;
		case DeviceReport::CURSOR_POSITION: {
			int row, col;
			active->cursor(row, col);
			replies += CSI;
			replies += std::to_string(row + 1);
			replies += REPLY_SEPARATOR;
			replies += std::to_string(col + 1);
			replies += CURSOR_REPORT_FINAL;
			break;
		}
		default:
			break;
	}
}

void RenderGrid::reportAttributes(const ParsedAnsi &csi) {
	if (csi.arg(0, 0) != 0) {
		return;
	}
	if (!csi.hasPrefix()) {
		replies += PRIMARY_ATTRIBUTES_REPLY;
	} else if (csi.prefix() == SECONDARY_ATTRIBUTES_PREFIX) {
		replies += SECONDARY_ATTRIBUTES_REPLY;
	}
}

void RenderGrid::setPrivateMode(PrivateMode mode) {
	switch (mode) {
		case PrivateMode::APP_CURSOR_KEYS:
			app_cursor_keys = true;
			break;
		case PrivateMode::SHOW_CURSOR:
			cursor_visible = true;
			break;
		case PrivateMode::MOUSE_PRESS:
			mouse_tracking = MouseTracking::PRESS;
			break;
		case PrivateMode::MOUSE_DRAG:
			mouse_tracking = MouseTracking::DRAG;
			break;
		case PrivateMode::MOUSE_MOTION:
			mouse_tracking = MouseTracking::MOTION;
			break;
		case PrivateMode::FOCUS_EVENTS:
			focus_events = true;
			break;
		case PrivateMode::MOUSE_SGR:
			mouse_sgr = true;
			break;
		case PrivateMode::ALT_SCREEN_SAVE_CURSOR:
			if (active != &alt_screen) {
				pen.save(PenSlot::MAIN);
			}
			enterAltScreen();
			break;
		case PrivateMode::ALT_SCREEN:
		case PrivateMode::ALT_SCREEN_CLEAR:
			enterAltScreen();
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
		case PrivateMode::SHOW_CURSOR:
			cursor_visible = false;
			break;
		case PrivateMode::MOUSE_PRESS:
		case PrivateMode::MOUSE_DRAG:
		case PrivateMode::MOUSE_MOTION:
			mouse_tracking = MouseTracking::OFF;
			break;
		case PrivateMode::FOCUS_EVENTS:
			focus_events = false;
			break;
		case PrivateMode::MOUSE_SGR:
			mouse_sgr = false;
			break;
		case PrivateMode::ALT_SCREEN_SAVE_CURSOR:
			if (active == &alt_screen) {
				active = &main_screen;
				pen.restore(PenSlot::MAIN);
				applyPen();
			}
			break;
		case PrivateMode::ALT_SCREEN:
		case PrivateMode::ALT_SCREEN_CLEAR:
			active = &main_screen;
			break;
		default:
			break;
	}
}

void RenderGrid::enterAltScreen() {
	if (active == &alt_screen) {
		return;
	}
	main_screen.scrollViewToBottom();
	active = &alt_screen;
	alt_screen.setScrollRegion(0, height - 1);
	alt_screen.eraseInDisplay(EraseMode::ALL);
	alt_screen.moveCursor(0, 0);
}

void RenderGrid::saveOrRestorePen(const PtyData &escape) {
	if (escape.ansicode.size() != 1) {
		return;
	}
	switch (static_cast<EscapeCommand>(escape.ansicode[0])) {
		case EscapeCommand::SAVE_CURSOR:
			pen.save(activeSlot());
			break;
		case EscapeCommand::RESTORE_CURSOR:
			pen.restore(activeSlot());
			applyPen();
			break;
		default:
			break;
	}
}

PenSlot RenderGrid::activeSlot() const {
	return active == &main_screen ? PenSlot::MAIN : PenSlot::ALT;
}

void RenderGrid::applyPen() {
	main_screen.setPen(pen.style());
	alt_screen.setPen(pen.style());
}
