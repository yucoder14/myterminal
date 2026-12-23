#include "gui/wxTerminal.h"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include <wx/dcbuffer.h>
#include <wx/graphics.h>

#include "values/Cell.h"
#include "values/Color.h"
#include "values/Keys.h"
#include "values/Mouse.h"
#include "values/Reports.h"

wxTerminal::wxTerminal(
		wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size,
		const Setting &settings)
: wxWindow(parent, id, pos, size) {

	SetBackgroundStyle(wxBG_STYLE_PAINT);
	setColors(settings);
	setFont(settings);

	if (!shell.spawn("/bin/bash", {"bash"})) {
		Close(true);
	} else {
		pty_source = wxEventLoopBase::AddSourceForFD(
				shell.fd(), this, wxEVENT_SOURCE_INPUT | wxEVENT_SOURCE_EXCEPTION);
		shell.setWindowSize(viewport.grid().getHeight(), viewport.grid().getWidth());
	}

	this->Bind(wxEVT_PAINT, &wxTerminal::render, this);
	this->Bind(wxEVT_CHAR, &wxTerminal::processKeyPress, this);
	this->Bind(wxEVT_SIZE, &wxTerminal::onResize, this);
	this->Bind(wxEVT_MOUSEWHEEL, &wxTerminal::onMouseWheel, this);
	this->Bind(wxEVT_LEFT_DOWN, &wxTerminal::onMouseButton, this);
	this->Bind(wxEVT_LEFT_UP, &wxTerminal::onMouseButton, this);
	this->Bind(wxEVT_MIDDLE_DOWN, &wxTerminal::onMouseButton, this);
	this->Bind(wxEVT_MIDDLE_UP, &wxTerminal::onMouseButton, this);
	this->Bind(wxEVT_RIGHT_DOWN, &wxTerminal::onMouseButton, this);
	this->Bind(wxEVT_RIGHT_UP, &wxTerminal::onMouseButton, this);
	this->Bind(wxEVT_MOTION, &wxTerminal::onMouseMotion, this);
	this->Bind(wxEVT_SET_FOCUS, &wxTerminal::onFocus, this);
	this->Bind(wxEVT_KILL_FOCUS, &wxTerminal::onFocus, this);
}

wxTerminal::~wxTerminal() {
	delete pty_source;
	pty_source = nullptr;
}

void wxTerminal::OnReadWaiting() {
	if (shell.exited()) {
		return;
	}

	std::vector<char> bytes;
	shell.read(bytes);

	if (!bytes.empty()) {
		std::vector<PtyData> tokens = parser.parse(bytes);
		raw_data.insert(raw_data.end(), std::make_move_iterator(tokens.begin()), std::make_move_iterator(tokens.end()));
		viewport.grid().formatRawData(raw_data);
		viewport.update();
		writeReplies();
		Refresh();
	}

	if (shell.exited()) {
		CallAfter(&wxTerminal::onShellExit);
	}
}

void wxTerminal::OnExceptionWaiting() {
	OnReadWaiting();
}

void wxTerminal::onShellExit() {
	delete pty_source;
	pty_source = nullptr;

	shell.close();

	GetParent()->Close();
}

void wxTerminal::render(wxPaintEvent &WXUNUSED(event)) {
	wxPaintDC dc(this);

	dc.Clear();
	wxGraphicsContext *gc = wxGraphicsContext::Create(dc);

	if (gc) {
		for (int row = 0; row < viewport.grid().getHeight(); row++) {
			for (int col = 0; col < viewport.grid().getWidth(); col++) {
				const Cell *cell = viewport.cellAt(row, col);
				if (cell == nullptr) {
					continue;
				}

				const Style &style = cell->style;
				wxColour foreground = colour(style.foreground, default_foreground);
				wxColour background = colour(style.background, default_background);
				bool fill = style.background.kind != ColorKind::DEFAULT;
				if (style.inverse) {
					std::swap(foreground, background);
					fill = true;
				}
				if (style.dim) {
					foreground = wxColour(
						(foreground.Red() + background.Red()) / 2,
						(foreground.Green() + background.Green()) / 2,
						(foreground.Blue() + background.Blue()) / 2);
				}

				int x = col * font_width;
				int y = row * font_height;
				if (fill) {
					dc.SetPen(*wxTRANSPARENT_PEN);
					dc.SetBrush(wxBrush(background));
					dc.DrawRectangle(x, y, font_width, font_height);
				}
				if (cell->keycode != 0 && !style.hidden) {
					dc.SetFont(fontFor(style.bold, style.italic));
					dc.SetTextForeground(foreground);
					dc.DrawText(wxUniChar(static_cast<int>(cell->keycode)), x, y);
				}
				if (style.underline || style.strikethrough) {
					dc.SetPen(wxPen(foreground));
					if (style.underline) {
						int line_y = y + font_height * 9 / 10;
						dc.DrawLine(x, line_y, x + font_width, line_y);
					}
					if (style.strikethrough) {
						int line_y = y + font_height / 2;
						dc.DrawLine(x, line_y, x + font_width, line_y);
					}
				}
			}
		}

		int cursor_row, cursor_col;
		viewport.cursor(cursor_row, cursor_col);
		if (viewport.grid().cursorVisible() && cursor_row >= 0 && cursor_row < viewport.grid().getHeight()) {
			dc.SetPen(*wxTRANSPARENT_PEN);
			dc.SetBrush(wxBrush(colour(Color{}, default_foreground)));
			dc.DrawRectangle(cursor_col * font_width, cursor_row * font_height, font_width, font_height);
		}

		delete gc;
	}
}

void wxTerminal::processKeyPress(wxKeyEvent &event) {
	std::string out;

	wxChar unicode = event.GetUnicodeKey();
	if (unicode != WXK_NONE) {
		if (event.GetModifiers() == wxMOD_RAW_CONTROL && unicode >= '@' && unicode <= '~') {
			out.push_back(static_cast<char>(unicode & CONTROL_MASK));
		} else {
			out.push_back(static_cast<char>(unicode));
		}
	} else {
		bool application = viewport.grid().appCursorKeys();
		switch (event.GetKeyCode()) {
			case WXK_UP:
				out += application ? APP_ARROW_UP : ARROW_UP;
				break;
			case WXK_DOWN:
				out += application ? APP_ARROW_DOWN : ARROW_DOWN;
				break;
			case WXK_RIGHT:
				out += application ? APP_ARROW_RIGHT : ARROW_RIGHT;
				break;
			case WXK_LEFT:
				out += application ? APP_ARROW_LEFT : ARROW_LEFT;
				break;
		}
	}

	if (!out.empty()) {
		viewport.scrollToBottom();
		Refresh();
	}

	shell.write(out);
}

void wxTerminal::onResize(wxSizeEvent &event) {
	fitGridToWindow();
	event.Skip();
}

void wxTerminal::onMouseWheel(wxMouseEvent &event) {
	if (event.GetWheelAxis() != wxMOUSE_WHEEL_VERTICAL || event.GetWheelDelta() == 0) {
		return;
	}

	wheel_remainder += event.GetWheelRotation();
	int steps = wheel_remainder / event.GetWheelDelta();
	wheel_remainder %= event.GetWheelDelta();

	int rows = steps * std::max(1, event.GetLinesPerAction());
	if (rows == 0) {
		return;
	}

	if (viewport.grid().mouseTracking() != MouseTracking::OFF) {
		MouseButton button = rows > 0 ? MouseButton::WHEEL_UP : MouseButton::WHEEL_DOWN;
		for (int i = 0; i < std::abs(rows); i++) {
			reportMouse(button, event, false, false);
		}
	} else if (viewport.grid().altScreenActive()) {
		std::string out;
		bool application = viewport.grid().appCursorKeys();
		std::string_view up = application ? APP_ARROW_UP : ARROW_UP;
		std::string_view down = application ? APP_ARROW_DOWN : ARROW_DOWN;
		std::string_view arrow = rows > 0 ? up : down;
		for (int i = 0; i < std::abs(rows); i++) {
			out += arrow;
		}
		shell.write(out);
	} else {
		viewport.scroll(rows);
		Refresh();
	}
}

void wxTerminal::onMouseButton(wxMouseEvent &event) {
	if (event.ButtonDown()) {
		SetFocus();
	}
	if (viewport.grid().mouseTracking() == MouseTracking::OFF) {
		event.Skip();
		return;
	}

	MouseButton button;
	switch (event.GetButton()) {
		case wxMOUSE_BTN_LEFT:
			button = MouseButton::LEFT;
			break;
		case wxMOUSE_BTN_MIDDLE:
			button = MouseButton::MIDDLE;
			break;
		case wxMOUSE_BTN_RIGHT:
			button = MouseButton::RIGHT;
			break;
		default:
			return;
	}

	if (event.ButtonDown()) {
		if (!HasCapture()) {
			CaptureMouse();
		}
	} else if (HasCapture() && !event.ButtonIsDown(wxMOUSE_BTN_ANY)) {
		ReleaseMouse();
	}
	cellAtPointer(event, last_mouse_row, last_mouse_col);
	reportMouse(button, event, event.ButtonUp(), false);
}

void wxTerminal::onMouseMotion(wxMouseEvent &event) {
	MouseTracking tracking = viewport.grid().mouseTracking();
	bool dragging = event.LeftIsDown() || event.MiddleIsDown() || event.RightIsDown();
	if (tracking == MouseTracking::OFF || tracking == MouseTracking::PRESS
			|| (tracking == MouseTracking::DRAG && !dragging)) {
		event.Skip();
		return;
	}

	int row, col;
	cellAtPointer(event, row, col);
	if (row == last_mouse_row && col == last_mouse_col) {
		return;
	}
	last_mouse_row = row;
	last_mouse_col = col;

	MouseButton button = MouseButton::RELEASE;
	if (event.LeftIsDown()) {
		button = MouseButton::LEFT;
	} else if (event.MiddleIsDown()) {
		button = MouseButton::MIDDLE;
	} else if (event.RightIsDown()) {
		button = MouseButton::RIGHT;
	}
	reportMouse(button, event, false, true);
}

void wxTerminal::onFocus(wxFocusEvent &event) {
	if (viewport.grid().focusEvents()) {
		shell.write(event.GetEventType() == wxEVT_SET_FOCUS ? FOCUS_IN : FOCUS_OUT);
	}
	event.Skip();
}

void wxTerminal::cellAtPointer(const wxMouseEvent &event, int &row, int &col) const {
	wxPoint position = event.GetPosition();
	row = std::clamp(position.y / font_height, 0, viewport.grid().getHeight() - 1);
	col = std::clamp(position.x / font_width, 0, viewport.grid().getWidth() - 1);
}

void wxTerminal::reportMouse(MouseButton button, const wxMouseEvent &event, bool release, bool motion) {
	int row, col;
	cellAtPointer(event, row, col);

	int code = static_cast<int>(button);
	if (release && !viewport.grid().mouseSgr()) {
		code = static_cast<int>(MouseButton::RELEASE);
	}
	if (event.ShiftDown()) {
		code += MOUSE_SHIFT;
	}
	if (event.AltDown()) {
		code += MOUSE_ALT;
	}
	if (event.RawControlDown()) {
		code += MOUSE_CONTROL;
	}
	if (motion) {
		code += MOUSE_MOTION_FLAG;
	}

	std::string out;
	if (viewport.grid().mouseSgr()) {
		out += MOUSE_SGR_PREFIX;
		out += std::to_string(code);
		out += REPLY_SEPARATOR;
		out += std::to_string(col + 1);
		out += REPLY_SEPARATOR;
		out += std::to_string(row + 1);
		out += release ? MOUSE_SGR_RELEASE : MOUSE_SGR_PRESS;
	} else {
		if (col + 1 > MOUSE_LEGACY_LAST || row + 1 > MOUSE_LEGACY_LAST) {
			return;
		}
		out += MOUSE_LEGACY_PREFIX;
		out.push_back(static_cast<char>(MOUSE_LEGACY_OFFSET + code));
		out.push_back(static_cast<char>(MOUSE_LEGACY_OFFSET + col + 1));
		out.push_back(static_cast<char>(MOUSE_LEGACY_OFFSET + row + 1));
	}
	shell.write(out);
}

void wxTerminal::writeReplies() {
	std::string replies = viewport.grid().takeReplies();
	if (!replies.empty()) {
		shell.write(replies);
	}
}

void wxTerminal::setColors(const Setting &settings) {
	default_foreground = settings.foreground;
	default_background = settings.background;
	SetBackgroundColour(colour(Color{}, default_background));
	Refresh();
}

void wxTerminal::setFont(const Setting &settings) {
	regular_font = wxFont(
		settings.fonts.size,
		wxFONTFAMILY_TELETYPE,
		wxFONTSTYLE_NORMAL,
		wxFONTWEIGHT_NORMAL,
		false,
		settings.fonts.face_name
	);
	bold_font = regular_font.Bold();
	italic_font = regular_font.Italic();
	bold_italic_font = bold_font.Italic();
	SetFont(regular_font);
	wxSize dim = GetFont().GetPixelSize();
	font_height = std::max(1, dim.GetHeight());
	font_width = std::max(1, dim.GetWidth());

	fitGridToWindow();
	Refresh();
}

void wxTerminal::fitGridToWindow() {
	GetSize(&window_width, &window_height);

	int rows = std::max(1, window_height / font_height);
	int cols = std::max(1, window_width / font_width);

	if (rows != viewport.grid().getHeight() || cols != viewport.grid().getWidth()) {
		viewport.resize(rows, cols);
		shell.setWindowSize(viewport.grid().getHeight(), viewport.grid().getWidth());
		Refresh();
	}
}

wxColour wxTerminal::colour(const Color &color, const Rgb &fallback) const {
	switch (color.kind) {
		case ColorKind::DEFAULT:
			return wxColour(fallback.red, fallback.green, fallback.blue);
		case ColorKind::RGB:
			return wxColour(color.red, color.green, color.blue);
		case ColorKind::INDEXED:
			break;
	}

	int index = color.index;
	if (index < static_cast<int>(ANSI_PALETTE.size())) {
		const Rgb &rgb = ANSI_PALETTE[index];
		return wxColour(rgb.red, rgb.green, rgb.blue);
	}
	if (index >= GRAYSCALE_FIRST) {
		int level = GRAYSCALE_BASE + GRAYSCALE_STEP * (index - GRAYSCALE_FIRST);
		return wxColour(level, level, level);
	}

	int cube = index - COLOR_CUBE_FIRST;
	int red = cube / (COLOR_CUBE_SIDE * COLOR_CUBE_SIDE);
	int green = cube / COLOR_CUBE_SIDE % COLOR_CUBE_SIDE;
	int blue = cube % COLOR_CUBE_SIDE;
	auto level = [](int step) {
		return step == 0 ? 0 : COLOR_CUBE_BASE + COLOR_CUBE_STEP * step;
	};
	return wxColour(level(red), level(green), level(blue));
}

const wxFont &wxTerminal::fontFor(bool bold, bool italic) const {
	if (bold && italic) {
		return bold_italic_font;
	}
	if (bold) {
		return bold_font;
	}
	if (italic) {
		return italic_font;
	}
	return regular_font;
}
