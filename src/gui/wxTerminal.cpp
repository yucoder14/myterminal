#include "gui/wxTerminal.h"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <string>
#include <string_view>
#include <vector>

#include <wx/dcbuffer.h>
#include <wx/graphics.h>

#include "values/Constants.h"

wxTerminal::wxTerminal(
		wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size,
		const Setting &settings)
: wxWindow(parent, id, pos, size) {

	SetBackgroundStyle(wxBG_STYLE_PAINT);
	setBackground(settings);
	setFont(settings);

	if (!shell.spawn("/bin/bash", {"bash"})) {
		Close(true);
	} else {
		pty_source = wxEventLoopBase::AddSourceForFD(
				shell.fd(), this, wxEVENT_SOURCE_INPUT | wxEVENT_SOURCE_EXCEPTION);
		shell.setWindowSize(grid.getHeight(), grid.getWidth());
	}

	this->Bind(wxEVT_PAINT, &wxTerminal::render, this);
	this->Bind(wxEVT_CHAR, &wxTerminal::processKeyPress, this);
	this->Bind(wxEVT_SIZE, &wxTerminal::onResize, this);
	this->Bind(wxEVT_MOUSEWHEEL, &wxTerminal::onMouseWheel, this);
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
		grid.formatRawData(raw_data);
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
		const Screen &screen = grid.getActiveScreen();
		dc.SetTextForeground(*wxWHITE);

		for (int row = 0; row < grid.getHeight(); row++) {
			for (int col = 0; col < grid.getWidth(); col++) {
				const Cell *cell = screen.cellAt(row, col);
				if (cell == nullptr) {
					continue;
				}
				wxUniChar b(static_cast<int>(cell->keycode));
				dc.DrawText(b, col * font_width, row * font_height);
			}
		}

		int cursor_row, cursor_col;
		grid.viewCursor(cursor_row, cursor_col);
		if (cursor_row >= 0 && cursor_row < grid.getHeight()) {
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
		bool application = grid.appCursorKeys();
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
		grid.scrollViewToBottom();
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

	if (grid.altScreenActive()) {
		std::string out;
		bool application = grid.appCursorKeys();
		std::string_view up = application ? APP_ARROW_UP : ARROW_UP;
		std::string_view down = application ? APP_ARROW_DOWN : ARROW_DOWN;
		std::string_view arrow = rows > 0 ? up : down;
		for (int i = 0; i < std::abs(rows); i++) {
			out += arrow;
		}
		shell.write(out);
	} else {
		grid.scrollView(rows);
		Refresh();
	}
}

void wxTerminal::setBackground(const Setting &settings) {
	SetBackgroundColour(wxColour(
		settings.background.red,
		settings.background.green,
		settings.background.blue
	));
	Refresh();
}

void wxTerminal::setFont(const Setting &settings) {
	SetFont(wxFont(
		settings.fonts.size,
		wxFONTFAMILY_TELETYPE,
		wxFONTSTYLE_NORMAL,
		wxFONTWEIGHT_NORMAL,
		false,
		settings.fonts.face_name
	));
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

	if (rows != grid.getHeight() || cols != grid.getWidth()) {
		grid.resize(rows, cols);
		shell.setWindowSize(grid.getHeight(), grid.getWidth());
		Refresh();
	}
}
