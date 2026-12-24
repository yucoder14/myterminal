#include "widgets/terminal/wxTerminal.h"

#include <algorithm>
#include <string>
#include <utility>
#include <vector>

#include <wx/dcbuffer.h>

#include "widgets/Events.h"
#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Color.h"
#include "widgets/terminal/core/values/Keys.h"
#include "widgets/terminal/core/values/Mouse.h"
#include "widgets/terminal/core/values/Unicode.h"

wxTerminal::wxTerminal(
		wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size,
		const Setting &settings)
: wxWindow(parent, id, pos, size, wxWANTS_CHARS) {

	SetBackgroundStyle(wxBG_STYLE_PAINT);
	setColors(settings);
	setFont(settings);

	if (!shell.spawn("/bin/bash", {"bash"})) {
		requestClose();
	} else {
		pty_source = wxEventLoopBase::AddSourceForFD(
				shell.fd(), this, wxEVENT_SOURCE_INPUT | wxEVENT_SOURCE_EXCEPTION);
		shell.setWindowSize(terminal.rows(), terminal.cols());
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
		shell.write(terminal.feed(bytes));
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

	requestClose();
}

void wxTerminal::requestClose() {
	wxCommandEvent request(EVT_TERMINAL_CLOSE_REQUEST);
	request.SetEventObject(this);
	wxPostEvent(this, request);
}

void wxTerminal::render(wxPaintEvent &WXUNUSED(event)) {
	wxPaintDC dc(this);

	wxRect box = GetUpdateRegion().GetBox();
	wxColour default_fill = colour(Color{}, default_background);
	dc.SetPen(*wxTRANSPARENT_PEN);
	dc.SetBrush(wxBrush(default_fill));
	dc.DrawRectangle(box);

	int first_row = std::max(0, box.GetTop() / font_height);
	int last_row = std::min(terminal.rows() - 1, box.GetBottom() / font_height);

	wxColour current_fill = default_fill;
	wxColour current_text;
	const wxFont *current_font = nullptr;

	for (int row = first_row; row <= last_row; row++) {
		for (int col = 0; col < terminal.cols(); col++) {
			const Cell *cell = terminal.cellAt(row, col);
			if (cell == nullptr || cell->width == CellWidth::SPACER) {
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
			int cell_width = cell->width == CellWidth::WIDE ? WIDE_COLUMNS * font_width : font_width;
			if (fill) {
				if (background != current_fill) {
					dc.SetBrush(wxBrush(background));
					current_fill = background;
				}
				dc.DrawRectangle(x, y, cell_width, font_height);
			}
			bool blank = cell->keycode == ' ' && cell->combining.empty();
			if (cell->keycode != 0 && !blank && !style.hidden) {
				const wxFont &font = fontFor(style.bold, style.italic);
				if (&font != current_font) {
					dc.SetFont(font);
					current_font = &font;
				}
				if (foreground != current_text) {
					dc.SetTextForeground(foreground);
					current_text = foreground;
				}
				dc.DrawText(glyph(*cell), x, y);
			}
			if (style.underline || style.strikethrough) {
				dc.SetPen(wxPen(foreground));
				if (style.underline) {
					int line_y = y + font_height * 9 / 10;
					dc.DrawLine(x, line_y, x + cell_width, line_y);
				}
				if (style.strikethrough) {
					int line_y = y + font_height / 2;
					dc.DrawLine(x, line_y, x + cell_width, line_y);
				}
				dc.SetPen(*wxTRANSPARENT_PEN);
			}
		}
	}

	int cursor_row, cursor_col;
	if (terminal.cursor(cursor_row, cursor_col)) {
		const Cell *under = terminal.cellAt(cursor_row, cursor_col);
		int cursor_width = under != nullptr && under->width == CellWidth::WIDE ? WIDE_COLUMNS * font_width : font_width;
		dc.SetBrush(wxBrush(colour(Color{}, default_foreground)));
		dc.DrawRectangle(cursor_col * font_width, cursor_row * font_height, cursor_width, font_height);
	}
}

void wxTerminal::processKeyPress(wxKeyEvent &event) {
	wxKeyEvent typed(event);
	typed.SetEventType(EVT_TERMINAL_KEY);
	typed.SetEventObject(this);
	typed.ResumePropagation(wxEVENT_PROPAGATE_MAX);
	if (!ProcessWindowEvent(typed)) {
		type(event);
	}
}

void wxTerminal::type(const wxKeyEvent &event) {
	std::string out;

	wxChar unicode = event.GetUnicodeKey();
	if (unicode != WXK_NONE) {
		if (event.GetModifiers() == wxMOD_RAW_CONTROL && unicode >= '@' && unicode <= '~') {
			out = terminal.typeText(static_cast<char32_t>(unicode & CONTROL_MASK));
		} else {
			out = terminal.typeText(static_cast<char32_t>(unicode));
		}
	} else {
		switch (event.GetKeyCode()) {
			case WXK_UP:
				out = terminal.typeArrow(Arrow::UP);
				break;
			case WXK_DOWN:
				out = terminal.typeArrow(Arrow::DOWN);
				break;
			case WXK_RIGHT:
				out = terminal.typeArrow(Arrow::RIGHT);
				break;
			case WXK_LEFT:
				out = terminal.typeArrow(Arrow::LEFT);
				break;
		}
	}

	if (!out.empty()) {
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

	shell.write(terminal.wheel(rows, pointerAt(event)));
	Refresh();
}

void wxTerminal::onMouseButton(wxMouseEvent &event) {
	if (event.GetEventType() == wxEVT_LEFT_DOWN && event.ShiftDown()) {
		wxCommandEvent click(EVT_TERMINAL_SHIFT_CLICK);
		click.SetEventObject(this);
		if (ProcessWindowEvent(click)) {
			return;
		}
	}
	if (event.ButtonDown()) {
		SetFocus();
	}
	if (!terminal.mouseReporting()) {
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
	shell.write(terminal.mouseButton(button, pointerAt(event), event.ButtonUp()));
}

void wxTerminal::onMouseMotion(wxMouseEvent &event) {
	if (!terminal.mouseReporting()) {
		event.Skip();
		return;
	}

	MouseButton button = MouseButton::RELEASE;
	if (event.LeftIsDown()) {
		button = MouseButton::LEFT;
	} else if (event.MiddleIsDown()) {
		button = MouseButton::MIDDLE;
	} else if (event.RightIsDown()) {
		button = MouseButton::RIGHT;
	}
	shell.write(terminal.mouseMotion(button, pointerAt(event)));
}

void wxTerminal::onFocus(wxFocusEvent &event) {
	shell.write(terminal.focus(event.GetEventType() == wxEVT_SET_FOCUS));
	event.Skip();
}

MousePointer wxTerminal::pointerAt(const wxMouseEvent &event) const {
	wxPoint position = event.GetPosition();
	MousePointer pointer;
	pointer.row = std::clamp(position.y / font_height, 0, terminal.rows() - 1);
	pointer.col = std::clamp(position.x / font_width, 0, terminal.cols() - 1);
	pointer.shift = event.ShiftDown();
	pointer.alt = event.AltDown();
	pointer.control = event.RawControlDown();
	return pointer;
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

wxSize wxTerminal::cellSize() const {
	return wxSize(font_width, font_height);
}

void wxTerminal::fitGridToWindow() {
	GetSize(&window_width, &window_height);

	int rows = std::max(1, window_height / font_height);
	int cols = std::max(1, window_width / font_width);

	if (terminal.resize(rows, cols)) {
		shell.setWindowSize(terminal.rows(), terminal.cols());
		Refresh();
	}
}

wxString wxTerminal::glyph(const Cell &cell) const {
	wxString text(wxUniChar(static_cast<wxUint32>(cell.keycode)));
	for (char32_t mark : cell.combining) {
		text += wxUniChar(static_cast<wxUint32>(mark));
	}
	return text;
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
