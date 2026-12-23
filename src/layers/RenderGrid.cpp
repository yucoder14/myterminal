#include "layers/RenderGrid.h"

#include <algorithm>
#include <string>

#include "layers/CsiHandlers.h"
#include "layers/TokenHandlers.h"
#include "parsers/ParsedAnsi.h"
#include "values/ColorFormat.h"
#include "values/Constants.h"
#include "values/DeviceReport.h"
#include "values/EscapeCommand.h"
#include "values/SgrCode.h"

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
		selectGraphicRendition(parsed_ansi);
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
				saved_main_pen = pen;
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
				pen = saved_main_pen;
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
			savedPen() = pen;
			break;
		case EscapeCommand::RESTORE_CURSOR:
			pen = savedPen();
			applyPen();
			break;
		default:
			break;
	}
}

Style &RenderGrid::savedPen() {
	return active == &main_screen ? saved_main_pen : saved_alt_pen;
}

void RenderGrid::applyPen() {
	main_screen.setPen(pen);
	alt_screen.setPen(pen);
}

void RenderGrid::selectGraphicRendition(const ParsedAnsi &csi) {
	const std::vector<int> &args = csi.args();
	if (args.empty()) {
		pen = Style{};
	}

	for (std::size_t i = 0; i < args.size(); i++) {
		int code = args[i];
		if (code >= FOREGROUND_FIRST && code < FOREGROUND_FIRST + BASIC_COLOR_COUNT) {
			pen.foreground = Color{ColorKind::INDEXED, static_cast<unsigned char>(code - FOREGROUND_FIRST)};
			continue;
		}
		if (code >= BACKGROUND_FIRST && code < BACKGROUND_FIRST + BASIC_COLOR_COUNT) {
			pen.background = Color{ColorKind::INDEXED, static_cast<unsigned char>(code - BACKGROUND_FIRST)};
			continue;
		}
		if (code >= BRIGHT_FOREGROUND_FIRST && code < BRIGHT_FOREGROUND_FIRST + BASIC_COLOR_COUNT) {
			pen.foreground = Color{ColorKind::INDEXED,
				static_cast<unsigned char>(code - BRIGHT_FOREGROUND_FIRST + BASIC_COLOR_COUNT)};
			continue;
		}
		if (code >= BRIGHT_BACKGROUND_FIRST && code < BRIGHT_BACKGROUND_FIRST + BASIC_COLOR_COUNT) {
			pen.background = Color{ColorKind::INDEXED,
				static_cast<unsigned char>(code - BRIGHT_BACKGROUND_FIRST + BASIC_COLOR_COUNT)};
			continue;
		}

		switch (static_cast<SgrCode>(code)) {
			case SgrCode::RESET:
				pen = Style{};
				break;
			case SgrCode::BOLD:
				pen.bold = true;
				break;
			case SgrCode::DIM:
				pen.dim = true;
				break;
			case SgrCode::ITALIC:
				pen.italic = true;
				break;
			case SgrCode::UNDERLINE:
				pen.underline = true;
				break;
			case SgrCode::INVERSE:
				pen.inverse = true;
				break;
			case SgrCode::HIDDEN:
				pen.hidden = true;
				break;
			case SgrCode::STRIKETHROUGH:
				pen.strikethrough = true;
				break;
			case SgrCode::NORMAL_INTENSITY:
				pen.bold = false;
				pen.dim = false;
				break;
			case SgrCode::NOT_ITALIC:
				pen.italic = false;
				break;
			case SgrCode::NOT_UNDERLINED:
				pen.underline = false;
				break;
			case SgrCode::NOT_INVERSE:
				pen.inverse = false;
				break;
			case SgrCode::NOT_HIDDEN:
				pen.hidden = false;
				break;
			case SgrCode::NOT_STRIKETHROUGH:
				pen.strikethrough = false;
				break;
			case SgrCode::FOREGROUND_EXTENDED:
				i = readExtendedColor(args, i + 1, pen.foreground);
				break;
			case SgrCode::BACKGROUND_EXTENDED:
				i = readExtendedColor(args, i + 1, pen.background);
				break;
			case SgrCode::FOREGROUND_DEFAULT:
				pen.foreground = Color{};
				break;
			case SgrCode::BACKGROUND_DEFAULT:
				pen.background = Color{};
				break;
			default:
				break;
		}
	}

	applyPen();
}

std::size_t RenderGrid::readExtendedColor(const std::vector<int> &args, std::size_t at, Color &color) const {
	if (at >= args.size()) {
		return at;
	}
	switch (static_cast<ColorFormat>(args[at])) {
		case ColorFormat::INDEXED:
			if (at + 1 < args.size()) {
				color = Color{ColorKind::INDEXED, static_cast<unsigned char>(args[at + 1])};
			}
			return at + 1;
		case ColorFormat::RGB:
			if (at + 3 < args.size()) {
				color = Color{ColorKind::RGB, 0, static_cast<unsigned char>(args[at + 1]),
					static_cast<unsigned char>(args[at + 2]), static_cast<unsigned char>(args[at + 3])};
			}
			return at + 3;
		default:
			return at;
	}
}
