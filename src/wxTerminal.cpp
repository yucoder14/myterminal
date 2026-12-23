#include "wxTerminal.h"

#include <algorithm>
#include <iterator>
#include <string>
#include <vector>

#include <wx/dcbuffer.h>
#include <wx/graphics.h>

#include "Constants.h"

wxTerminal::wxTerminal(
		wxWindow *parent, wxWindowID id, const wxPoint &pos, const wxSize &size)
: wxWindow(parent, id, pos, size) {

	SetBackgroundStyle(wxBG_STYLE_PAINT);
	SetBackgroundColour(*wxBLACK);
	GetSize(&window_width, &window_height);

	font_size = 15;
	SetFont(wxFont(
		font_size,
		wxFONTFAMILY_TELETYPE,
		wxFONTSTYLE_NORMAL,
		wxFONTWEIGHT_NORMAL
	));
	wxSize dim = GetFont().GetPixelSize();
	font_height = std::max(1, dim.GetHeight());
	font_width = std::max(1, dim.GetWidth());

	grid_height = std::max(1, window_height / font_height);
	grid_width = std::max(1, window_width / font_width);
	grid.resize(grid_height, grid_width);

	if (!shell.spawn("/bin/bash", {"bash"})) {
		Close(true);
	} else {
		pty_source = wxEventLoopBase::AddSourceForFD(
				shell.fd(), this, wxEVENT_SOURCE_INPUT | wxEVENT_SOURCE_EXCEPTION);
		shell.setWindowSize(grid_height, grid_width);
	}

	this->Bind(wxEVT_PAINT, &wxTerminal::render, this);
	this->Bind(wxEVT_CHAR, &wxTerminal::processKeyPress, this);
	this->Bind(wxEVT_SIZE, &wxTerminal::onResize, this);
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
		screen.cursor(cursor_row, cursor_col);
		dc.DrawRectangle(cursor_col * font_width, cursor_row * font_height, font_width, font_height);

		delete gc;
	}
}

void wxTerminal::processKeyPress(wxKeyEvent &event) {
	std::string out;

	wxChar unicode = event.GetUnicodeKey();
	if (unicode != WXK_NONE) {
		if (unicode >= 32) {
			if (event.GetModifiers() == wxMOD_RAW_CONTROL) {
				out.push_back(static_cast<char>(unicode - 64));
			} else {
				out.push_back(static_cast<char>(unicode));
			}
		} else {
			switch (unicode) {
				case WXK_TAB:
					out.push_back(static_cast<char>(WXK_TAB));
					break;
				case WXK_RETURN:
					out.push_back(static_cast<char>(WXK_RETURN));
					break;
			}
		}
	} else {
		switch (event.GetKeyCode()) {
			case WXK_UP:
				out += ARROW_UP;
				break;
			case WXK_DOWN:
				out += ARROW_DOWN;
				break;
			case WXK_RIGHT:
				out += ARROW_RIGHT;
				break;
			case WXK_LEFT:
				out += ARROW_LEFT;
				break;
		}
	}

	shell.write(out);
}

void wxTerminal::onResize(wxSizeEvent &event) {
	GetSize(&window_width, &window_height);

	int new_height = std::max(1, window_height / font_height);
	int new_width = std::max(1, window_width / font_width);

	if (new_height != grid_height || new_width != grid_width) {
		grid_height = new_height;
		grid_width = new_width;
		grid.resize(grid_height, grid_width);
		shell.setWindowSize(grid_height, grid_width);
		Refresh();
	}

	event.Skip();
}
