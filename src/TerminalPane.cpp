#include "TerminalPane.h"

#include <algorithm>
#include <cmath>

#include <wx/clipbrd.h>
#include <wx/dcclient.h>
#include <wx/graphics.h>
#include <wx/menu.h>
#include <wx/time.h>

#include "values/Color.h"
#include "values/Geometry.h"
#include "values/Keys.h"
#include "values/Menu.h"
#include "values/Mouse.h"
#include "values/Unicode.h"

static wxColour toColour(const Rgb &c) {
	return wxColour(c.r, c.g, c.b);
}

/*** Construction *****************************************************/

TerminalPane::TerminalPane(wxWindow *parent, const std::string &workingDirectory)
: wxWindow(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxWANTS_CHARS | wxBORDER_NONE),
  screen(24, 80), timer(this) {
	SetBackgroundStyle(wxBG_STYLE_PAINT);

	regularFont = wxFont(wxFontInfo(FONT_SIZE).Family(wxFONTFAMILY_TELETYPE).FaceName(FONT_FACE));
	boldFont = regularFont.Bold();
	italicFont = regularFont.Italic();
	boldItalicFont = boldFont.Italic();
	measureFont();

	shell = std::make_unique<Shell>(screen.rows(), screen.cols(), workingDirectory);

	Bind(wxEVT_PAINT, &TerminalPane::OnPaint, this);
	Bind(wxEVT_SIZE, &TerminalPane::OnSize, this);
	Bind(wxEVT_TIMER, &TerminalPane::OnTimer, this, timer.GetId());
	Bind(wxEVT_KEY_DOWN, &TerminalPane::OnKeyDown, this);
	Bind(wxEVT_CHAR, &TerminalPane::OnChar, this);
	Bind(wxEVT_SET_FOCUS, &TerminalPane::OnFocus, this);
	Bind(wxEVT_KILL_FOCUS, &TerminalPane::OnBlur, this);
	Bind(wxEVT_MOUSE_CAPTURE_LOST, &TerminalPane::OnCaptureLost, this);
	Bind(wxEVT_MOUSEWHEEL, &TerminalPane::OnWheel, this);
	for (auto type : {wxEVT_LEFT_DOWN, wxEVT_LEFT_UP, wxEVT_LEFT_DCLICK, wxEVT_MIDDLE_DOWN,
			wxEVT_MIDDLE_UP, wxEVT_RIGHT_DOWN, wxEVT_RIGHT_UP, wxEVT_MOTION}) {
		Bind(type, &TerminalPane::OnMouse, this);
	}

	if (!shell->started()) {
		parser.feed("\x1b[31mcould not start a shell\x1b[m\r\n", screen);
	}
	timer.Start(POLL_INTERVAL_MS);
}

TerminalPane::~TerminalPane() {
	timer.Stop();
	if (HasCapture()) ReleaseMouse();
}

void TerminalPane::measureFont() {
	std::unique_ptr<wxGraphicsContext> gc(wxGraphicsContext::Create(this));
	if (!gc) return;
	gc->SetFont(regularFont, *wxWHITE);
	double width, height, descent, leading;
	const int samples = 100;
	gc->GetTextExtent(wxString(samples, 'M'), &width, &height, &descent, &leading);
	cellWidth = width / samples;
	cellHeight = std::ceil(height + leading);
	fontAscent = height - descent;
}

wxFont &TerminalPane::fontFor(uint16_t attrs) {
	bool bold = attrs & ATTR_BOLD;
	bool italic = attrs & ATTR_ITALIC;
	if (bold && italic) return boldItalicFont;
	if (bold) return boldFont;
	if (italic) return italicFont;
	return regularFont;
}

/*** Shell I/O ********************************************************/

void TerminalPane::sendToShell(std::string_view bytes) {
	screen.resetView();
	shell->write(bytes);
	Refresh(false);
}

void TerminalPane::type(const std::string &bytes) {
	if (onInput) {
		onInput(this, bytes);
	} else {
		sendToShell(bytes);
	}
}

std::string TerminalPane::title() const {
	return screen.title().empty() ? std::string("shell") : screen.title();
}

void TerminalPane::OnTimer(wxTimerEvent &) {
	if (exited) return;

	std::string output;
	shell->read(output, MAX_READ_PER_TICK);
	if (!output.empty()) {
		parser.feed(output, screen);
		std::string replies = screen.takeReplies();
		if (!replies.empty()) shell->write(replies);
		if (screen.takeTitleChanged() && onTitleChanged) onTitleChanged(this);
		screen.takeBell();
		if (screen.altScreenActive() != wasAltScreen) {
			wasAltScreen = screen.altScreenActive();
			selection.active = false;
		}
		needsRepaint = true;
	}
	shell->flush();

	if (needsRepaint) {
		// a program drawing a frame with synchronized output is waited for
		wxLongLong now = wxGetLocalTimeMillis();
		bool holding = false;
		if (screen.synchronizedOutput()) {
			if (syncStarted == 0) syncStarted = now;
			holding = (now - syncStarted).ToLong() < SYNC_TIMEOUT_MS;
		}
		if (!holding) {
			syncStarted = 0;
			needsRepaint = false;
			Refresh(false);
		}
	}

	if (!shell->alive()) {
		exited = true;
		timer.Stop();
		CallAfter([this] {
			if (onExit) onExit(this);
		});
	}
}

/*** Size *************************************************************/

void TerminalPane::OnSize(wxSizeEvent &event) {
	resizeToWindow();
	event.Skip();
}

void TerminalPane::resizeToWindow() {
	wxSize size = GetClientSize();
	int cols = std::max(1, static_cast<int>((size.GetWidth() - 2 * PANE_PADDING) / cellWidth));
	int rows = std::max(1, static_cast<int>((size.GetHeight() - 2 * PANE_PADDING) / cellHeight));
	if (rows == screen.rows() && cols == screen.cols()) return;
	screen.resize(rows, cols);
	shell->resize(rows, cols);
	Refresh(false);
}

/*** Drawing **********************************************************/

void TerminalPane::OnPaint(wxPaintEvent &) {
	wxPaintDC dc(this);
	std::unique_ptr<wxGraphicsContext> gc(wxGraphicsContext::Create(dc));
	if (!gc) return;
	gc->SetAntialiasMode(wxANTIALIAS_NONE);

	wxSize size = GetClientSize();
	gc->SetPen(*wxTRANSPARENT_PEN);
	gc->SetBrush(wxBrush(toColour(DEFAULT_BACKGROUND)));
	gc->DrawRectangle(0, 0, size.GetWidth(), size.GetHeight());

	for (int row = 0; row < screen.rows(); row++) {
		drawRow(*gc, row);
	}
	drawCursor(*gc);

	if (screen.scrollOffset() > 0) {
		wxString label = wxString::Format("%d/%d", screen.scrollOffset(), screen.historySize());
		gc->SetFont(regularFont, toColour(SCROLL_INDICATOR_COLOR));
		double w, h;
		gc->GetTextExtent(label, &w, &h);
		gc->DrawText(label, size.GetWidth() - w - PANE_PADDING * 2, PANE_PADDING);
	}
}

void TerminalPane::drawRow(wxGraphicsContext &gc, int row) {
	const Line &line = screen.visibleLine(row);
	long long selectionRow = screen.firstVisibleRow() + row + static_cast<long long>(screen.droppedLines());
	int count = std::min(static_cast<int>(line.cells.size()), screen.cols());
	double y = PANE_PADDING + row * cellHeight;
	auto xAt = [this](int col) { return PANE_PADDING + col * cellWidth; };

	auto colors = [&](int col, Rgb &fg, Rgb &bg) {
		const Style &style = line.cells[col].style;
		bool bold = style.attrs & ATTR_BOLD;
		fg = resolveColor(style.fg, true, bold);
		bg = resolveColor(style.bg, false, false);
		if (style.attrs & ATTR_INVERSE) std::swap(fg, bg);
		if (style.attrs & ATTR_DIM) fg = blend(fg, bg);
		if (style.attrs & ATTR_HIDDEN) fg = bg;
		if (selection.active && selected(selectionRow, col)) bg = SELECTION_COLOR;
	};

	// backgrounds, merged into runs of the same colour
	gc.SetPen(*wxTRANSPARENT_PEN);
	int runStart = 0;
	Rgb runBg = DEFAULT_BACKGROUND;
	for (int col = 0; col <= count; col++) {
		Rgb fg, bg = DEFAULT_BACKGROUND;
		if (col < count) colors(col, fg, bg);
		if (col == count || !(bg == runBg)) {
			if (!(runBg == DEFAULT_BACKGROUND) && col > runStart) {
				gc.SetBrush(wxBrush(toColour(runBg)));
				gc.DrawRectangle(xAt(runStart), y, (col - runStart) * cellWidth + 0.5, cellHeight);
			}
			runStart = col;
			runBg = bg;
		}
	}

	// text: ASCII runs in one call, other characters one at a time at their cell
	wxString run;
	int textStart = 0;
	Rgb textFg;
	uint16_t textAttrs = 0;
	auto flush = [&] {
		if (run.empty()) return;
		gc.SetFont(fontFor(textAttrs), toColour(textFg));
		gc.DrawText(run, xAt(textStart), y);
		run.clear();
	};

	for (int col = 0; col < count; col++) {
		const Cell &cell = line.cells[col];
		if (cell.width == 0) continue;
		Rgb fg, bg;
		colors(col, fg, bg);
		uint16_t attrs = cell.style.attrs;
		double width = cell.width * cellWidth;

		if (attrs & (ATTR_UNDERLINE | ATTR_STRIKE)) {
			gc.SetPen(wxPen(toColour(fg), 1));
			if (attrs & ATTR_UNDERLINE) {
				double ly = y + fontAscent + 1.5;
				gc.StrokeLine(xAt(col), ly, xAt(col) + width, ly);
			}
			if (attrs & ATTR_STRIKE) {
				double ly = y + cellHeight / 2;
				gc.StrokeLine(xAt(col), ly, xAt(col) + width, ly);
			}
			gc.SetPen(*wxTRANSPARENT_PEN);
		}

		if (cell.ch == BLANK_CHAR || (attrs & ATTR_HIDDEN)) {
			flush();
			continue;
		}
		bool ascii = cell.ch < 0x80 && cell.width == 1;
		uint16_t fontAttrs = attrs & (ATTR_BOLD | ATTR_ITALIC);
		if (ascii) {
			bool continues = !run.empty() && fg == textFg && fontAttrs == textAttrs &&
				col == textStart + static_cast<int>(run.length());
			if (!continues) {
				flush();
				textStart = col;
				textFg = fg;
				textAttrs = fontAttrs;
			}
			run += static_cast<wxChar>(cell.ch);
		} else {
			flush();
			gc.SetFont(fontFor(fontAttrs), toColour(fg));
			gc.DrawText(wxString(wxUniChar(static_cast<wxUint32>(cell.ch))), xAt(col), y);
		}
	}
	flush();
}

void TerminalPane::drawCursor(wxGraphicsContext &gc) {
	if (screen.scrollOffset() != 0 || !screen.cursorVisible()) return;
	int row = screen.cursorRow();
	int col = screen.cursorCol();
	const Line &line = screen.visibleLine(row);
	if (col >= static_cast<int>(line.cells.size())) return;
	if (col > 0 && line.cells[col].width == 0) col--;
	const Cell &cell = line.cells[col];
	double x = PANE_PADDING + col * cellWidth;
	double y = PANE_PADDING + row * cellHeight;
	double width = (cell.width == 2 ? 2 : 1) * cellWidth;

	if (!focused) {
		gc.SetPen(wxPen(toColour(CURSOR_COLOR), 1));
		gc.SetBrush(*wxTRANSPARENT_BRUSH);
		gc.DrawRectangle(x + 0.5, y + 0.5, width - 1, cellHeight - 1);
		return;
	}

	gc.SetPen(*wxTRANSPARENT_PEN);
	gc.SetBrush(wxBrush(toColour(CURSOR_COLOR)));
	switch (screen.cursorShape()) {
		case CursorShape::BAR:
			gc.DrawRectangle(x, y, 2, cellHeight);
			break;
		case CursorShape::UNDERLINE:
			gc.DrawRectangle(x, y + cellHeight - 2, width, 2);
			break;
		case CursorShape::BLOCK:
			gc.DrawRectangle(x, y, width, cellHeight);
			if (cell.ch != BLANK_CHAR) {
				gc.SetFont(fontFor(cell.style.attrs), toColour(DEFAULT_BACKGROUND));
				gc.DrawText(wxString(wxUniChar(static_cast<wxUint32>(cell.ch))), x, y);
			}
			break;
	}
}

/*** Keyboard *********************************************************/

std::string TerminalPane::cursorKey(char final, int modifiers) const {
	if (modifiers > 1) {
		return std::string(CSI_PREFIX) + "1;" + std::to_string(modifiers) + final;
	}
	return std::string(screen.appCursorKeys() ? SS3_PREFIX : CSI_PREFIX) + final;
}

void TerminalPane::OnKeyDown(wxKeyEvent &event) {
	int key = event.GetKeyCode();
	bool shift = event.ShiftDown();
	bool alt = event.AltDown();
	bool ctrl = event.RawControlDown();
#ifdef __WXOSX__
	// Command shortcuts belong to the menus
	if (event.CmdDown()) {
		event.Skip();
		return;
	}
#endif
	int modifiers = 1 + (shift ? MODIFIER_SHIFT : 0) + (alt ? MODIFIER_ALT : 0) + (ctrl ? MODIFIER_CTRL : 0);
	std::string meta = alt ? std::string(KEY_ESCAPE) : std::string();
	auto tilde = [modifiers](int code) {
		std::string s = std::string(CSI_PREFIX) + std::to_string(code);
		if (modifiers > 1) s += ";" + std::to_string(modifiers);
		return s + "~";
	};

	switch (key) {
		case WXK_UP: type(cursorKey(FINAL_UP, modifiers)); return;
		case WXK_DOWN: type(cursorKey(FINAL_DOWN, modifiers)); return;
		case WXK_RIGHT: type(cursorKey(FINAL_RIGHT, modifiers)); return;
		case WXK_LEFT: type(cursorKey(FINAL_LEFT, modifiers)); return;
		case WXK_HOME: type(cursorKey(FINAL_HOME, modifiers)); return;
		case WXK_END: type(cursorKey(FINAL_END, modifiers)); return;
		case WXK_PAGEUP:
		case WXK_PAGEDOWN:
			if (shift && !alt && !ctrl && !screen.altScreenActive()) {
				int page = std::max(1, screen.rows() - 1);
				screen.scrollView(key == WXK_PAGEUP ? page : -page);
				Refresh(false);
			} else {
				type(tilde(key == WXK_PAGEUP ? TILDE_PAGE_UP : TILDE_PAGE_DOWN));
			}
			return;
		case WXK_INSERT: type(tilde(TILDE_INSERT)); return;
		case WXK_DELETE: type(tilde(TILDE_DELETE)); return;
		case WXK_RETURN:
		case WXK_NUMPAD_ENTER: type(meta + std::string(KEY_ENTER)); return;
		case WXK_BACK:
			type(ctrl ? std::string(1, BACKSPACE_CHAR) : meta + std::string(KEY_BACKSPACE));
			return;
		case WXK_TAB: type(shift ? std::string(KEY_BACKTAB) : std::string(KEY_TAB)); return;
		case WXK_ESCAPE: type(std::string(KEY_ESCAPE)); return;
		default: break;
	}

	if (key >= WXK_F1 && key <= WXK_F12) {
		int n = key - WXK_F1;
		if (n < static_cast<int>(F1_TO_F4_FINALS.size())) {
			char final = F1_TO_F4_FINALS[n];
			type(modifiers > 1 ? std::string(CSI_PREFIX) + "1;" + std::to_string(modifiers) + final
				: std::string(SS3_PREFIX) + final);
		} else {
			type(tilde(FUNCTION_TILDE_CODES[n - F1_TO_F4_FINALS.size()]));
		}
		return;
	}

	if (ctrl) {
		int code = controlCode(key);
		if (code >= 0) {
			type(meta + std::string(1, static_cast<char>(code)));
			return;
		}
	}

	// Option acts as Meta: ESC followed by the key
	if (alt && !ctrl && key > ' ' && key < WXK_DELETE) {
		int ch = key;
		if (ch >= 'A' && ch <= 'Z' && !shift) ch = ch - 'A' + 'a';
		type(meta + std::string(1, static_cast<char>(ch)));
		return;
	}

	event.Skip(); // plain text arrives as a char event
}

void TerminalPane::OnChar(wxKeyEvent &event) {
	wxChar ch = event.GetUnicodeKey();
	if (ch == WXK_NONE) {
		event.Skip();
		return;
	}
	if (ch < ' ' || ch == WXK_DELETE) {
		type(std::string(1, static_cast<char>(ch)));
		return;
	}
	std::string bytes;
	appendUtf8(bytes, static_cast<char32_t>(ch));
	type(bytes);
}

/*** Focus ************************************************************/

void TerminalPane::OnFocus(wxFocusEvent &event) {
	focused = true;
	if (screen.focusEvents()) shell->write(FOCUS_IN);
	if (onFocused) onFocused(this);
	Refresh(false);
	event.Skip();
}

void TerminalPane::OnBlur(wxFocusEvent &event) {
	focused = false;
	if (screen.focusEvents()) shell->write(FOCUS_OUT);
	Refresh(false);
	event.Skip();
}

/*** Mouse ************************************************************/

TerminalPane::CellPos TerminalPane::cellAt(int x, int y) const {
	int col = static_cast<int>(std::floor((x - PANE_PADDING) / cellWidth));
	int row = static_cast<int>(std::floor((y - PANE_PADDING) / cellHeight));
	return {std::clamp(row, 0, screen.rows() - 1), std::clamp(col, 0, screen.cols() - 1)};
}

// Shift bypasses the program's mouse reporting so text can still be selected
bool TerminalPane::reportsMouse(const wxMouseEvent &event) const {
	return screen.mouseTracking() != MouseTracking::OFF && !event.ShiftDown();
}

void TerminalPane::sendMouseReport(int button, bool press, bool motion, CellPos cell,
		const wxMouseEvent &event) {
	int code = button;
	if (event.AltDown()) code |= MOUSE_FLAG_META;
	if (event.RawControlDown()) code |= MOUSE_FLAG_CTRL;
	if (motion) code |= MOUSE_FLAG_MOTION;

	std::string report;
	if (screen.mouseSgr()) {
		report = std::string(MOUSE_SGR_PREFIX) + std::to_string(code) + ";" +
			std::to_string(cell.col + 1) + ";" + std::to_string(cell.row + 1) + (press ? "M" : "m");
	} else {
		if (!press) code = (code & ~3) | MOUSE_BUTTON_NONE;
		auto encode = [](int v) {
			return static_cast<char>(std::min(v + MOUSE_LEGACY_OFFSET, MOUSE_LEGACY_MAX + MOUSE_LEGACY_OFFSET));
		};
		report = std::string(MOUSE_LEGACY_PREFIX) + encode(code) + encode(cell.col + 1) + encode(cell.row + 1);
	}
	shell->write(report);
}

void TerminalPane::OnMouse(wxMouseEvent &event) {
	wxEventType type = event.GetEventType();
	CellPos cell = cellAt(event.GetX(), event.GetY());

	bool down = type == wxEVT_LEFT_DOWN || type == wxEVT_LEFT_DCLICK ||
		type == wxEVT_MIDDLE_DOWN || type == wxEVT_RIGHT_DOWN;
	bool up = type == wxEVT_LEFT_UP || type == wxEVT_MIDDLE_UP || type == wxEVT_RIGHT_UP;
	int button = event.LeftIsDown() || type == wxEVT_LEFT_DOWN || type == wxEVT_LEFT_DCLICK || type == wxEVT_LEFT_UP
		? MOUSE_BUTTON_LEFT
		: (type == wxEVT_MIDDLE_DOWN || type == wxEVT_MIDDLE_UP) ? MOUSE_BUTTON_MIDDLE : MOUSE_BUTTON_RIGHT;

	if (down) {
		SetFocus();
#ifdef __WXOSX__
		bool toggle = event.CmdDown();
#else
		bool toggle = event.ControlDown() && event.AltDown();
#endif
		if (onClicked) onClicked(this, toggle);
		if (toggle) return; // Command-click only selects or deselects the pane
	}

	if (reportsMouse(event)) {
		if (down) {
			pressedButton = button;
			if (!HasCapture()) CaptureMouse();
			sendMouseReport(button, true, false, cell, event);
		} else if (up) {
			if (HasCapture()) ReleaseMouse();
			sendMouseReport(button, false, false, cell, event);
			pressedButton = -1;
		} else if (type == wxEVT_MOTION && (cell.row != lastMouseCell.row || cell.col != lastMouseCell.col)) {
			bool dragging = pressedButton >= 0 && event.ButtonIsDown(wxMOUSE_BTN_ANY);
			if (dragging && screen.mouseTracking() != MouseTracking::CLICKS) {
				sendMouseReport(pressedButton, true, true, cell, event);
			} else if (!dragging && screen.mouseTracking() == MouseTracking::MOTION) {
				sendMouseReport(MOUSE_BUTTON_NONE, true, true, cell, event);
			}
		}
		lastMouseCell = cell;
		return;
	}

	if (type == wxEVT_LEFT_DOWN || type == wxEVT_LEFT_DCLICK) {
		// count clicks ourselves: platforms differ in when they send DCLICK
		wxLongLong now = wxGetLocalTimeMillis();
		bool repeat = (now - lastClickTime).ToLong() < MULTI_CLICK_MS &&
			cell.row == lastClickCell.row && cell.col == lastClickCell.col;
		if (type == wxEVT_LEFT_DCLICK && repeat && clickCount >= 2) return; // DCLICK echoing a DOWN
		clickCount = repeat ? clickCount % 3 + 1 : 1;
		lastClickTime = now;
		lastClickCell = cell;
		startSelection(cell, clickCount);
		selecting = true;
		if (!HasCapture()) CaptureMouse();
	} else if (type == wxEVT_MOTION && selecting && event.LeftIsDown()) {
		if (event.GetY() < 0) screen.scrollView(1);
		if (event.GetY() > GetClientSize().GetHeight()) screen.scrollView(-1);
		extendSelection(cell);
	} else if (type == wxEVT_LEFT_UP) {
		if (HasCapture()) ReleaseMouse();
		selecting = false;
		if (selection.unit == 1 && selection.anchorRow == selection.endRow &&
				selection.anchorCol == selection.endCol) {
			selection.active = false; // a plain click selects nothing
			Refresh(false);
		}
	} else if (type == wxEVT_RIGHT_DOWN) {
		showContextMenu(event.GetPosition());
	} else if (type == wxEVT_MIDDLE_DOWN) {
		paste();
	}
	lastMouseCell = cell;
}

void TerminalPane::OnWheel(wxMouseEvent &event) {
	if (event.GetWheelAxis() != wxMOUSE_WHEEL_VERTICAL) return;
	// trackpads send many small steps: keep the remainder between events
	int delta = std::max(1, event.GetWheelDelta());
	wheelRemainder += event.GetWheelRotation() * WHEEL_LINES;
	int lines = wheelRemainder / delta;
	wheelRemainder -= lines * delta;
	if (lines == 0) return;

	CellPos cell = cellAt(event.GetX(), event.GetY());
	if (reportsMouse(event)) {
		int button = lines > 0 ? MOUSE_WHEEL_UP : MOUSE_WHEEL_DOWN;
		for (int i = 0; i < std::abs(lines); i++) sendMouseReport(button, true, false, cell, event);
	} else if (screen.altScreenActive()) {
		// programs on the alternate screen (less, man) scroll with the arrow keys
		if (screen.alternateScroll()) {
			std::string keys;
			for (int i = 0; i < std::abs(lines); i++) keys += cursorKey(lines > 0 ? FINAL_UP : FINAL_DOWN, 1);
			shell->write(keys);
		}
	} else {
		screen.scrollView(lines);
		Refresh(false);
	}
}

void TerminalPane::OnCaptureLost(wxMouseCaptureLostEvent &) {
	selecting = false;
	pressedButton = -1;
}

void TerminalPane::showContextMenu(const wxPoint &position) {
	wxMenu menu;
	menu.Append(wxID_COPY, "Copy")->Enable(selection.active);
	menu.Append(wxID_PASTE, "Paste");
	menu.AppendSeparator();
	menu.Append(ID_SPLIT_HORIZONTAL, "Split Horizontally");
	menu.Append(ID_SPLIT_VERTICAL, "Split Vertically");
	menu.Append(ID_TOGGLE_SYNC, "Toggle Sync");
	menu.AppendSeparator();
	menu.Append(ID_CLEAR_SCROLLBACK, "Clear Scrollback");
	menu.Append(ID_CLOSE_PANE, "Close Pane");
	PopupMenu(&menu, position);
}

/*** Selection and clipboard ******************************************/

void TerminalPane::startSelection(CellPos cell, int clicks) {
	long long row = screen.firstVisibleRow() + cell.row + static_cast<long long>(screen.droppedLines());
	selection = {true, row, row, cell.col, cell.col, clicks};
	Refresh(false);
}

void TerminalPane::extendSelection(CellPos cell) {
	selection.endRow = screen.firstVisibleRow() + cell.row + static_cast<long long>(screen.droppedLines());
	selection.endCol = cell.col;
	Refresh(false);
}

void TerminalPane::expandToWord(long long absoluteRow, int &startCol, int &endCol) const {
	const Line &line = screen.lineAt(static_cast<int>(absoluteRow));
	int count = static_cast<int>(line.cells.size());
	auto isWord = [&](int col) {
		if (col < 0 || col >= count) return false;
		char32_t ch = line.cells[col].ch;
		return line.cells[col].width == 0 || WORD_SEPARATORS.find(ch) == std::u32string_view::npos;
	};
	if (!isWord(startCol)) return;
	while (isWord(startCol - 1)) startCol--;
	while (isWord(endCol + 1)) endCol++;
}

void TerminalPane::normalizedSelection(long long &startRow, int &startCol, long long &endRow, int &endCol) const {
	startRow = selection.anchorRow;
	startCol = selection.anchorCol;
	endRow = selection.endRow;
	endCol = selection.endCol;
	if (endRow < startRow || (endRow == startRow && endCol < startCol)) {
		std::swap(startRow, endRow);
		std::swap(startCol, endCol);
	}
	long long dropped = static_cast<long long>(screen.droppedLines());
	if (selection.unit == 2) {
		int ignored = startCol;
		expandToWord(startRow - dropped, startCol, ignored);
		ignored = endCol;
		expandToWord(endRow - dropped, ignored, endCol);
	} else if (selection.unit == 3) {
		startCol = 0;
		endCol = screen.cols() - 1;
	}
}

bool TerminalPane::selected(long long row, int col) const {
	long long startRow, endRow;
	int startCol, endCol;
	normalizedSelection(startRow, startCol, endRow, endCol);
	if (row < startRow || row > endRow) return false;
	if (row == startRow && col < startCol) return false;
	if (row == endRow && col > endCol) return false;
	return true;
}

void TerminalPane::copySelection() {
	if (!selection.active) return;
	long long startRow, endRow;
	int startCol, endCol;
	normalizedSelection(startRow, startCol, endRow, endCol);
	long long dropped = static_cast<long long>(screen.droppedLines());
	std::string text = screen.text(static_cast<int>(std::max(0LL, startRow - dropped)), startCol,
		static_cast<int>(std::max(0LL, endRow - dropped)), endCol);
	if (wxTheClipboard->Open()) {
		wxTheClipboard->SetData(new wxTextDataObject(wxString::FromUTF8(text)));
		wxTheClipboard->Close();
	}
}

void TerminalPane::paste() {
	if (!wxTheClipboard->Open()) return;
	wxTextDataObject data;
	bool ok = wxTheClipboard->IsSupported(wxDF_UNICODETEXT) && wxTheClipboard->GetData(data);
	wxTheClipboard->Close();
	if (!ok) return;

	wxScopedCharBuffer utf8 = data.GetText().utf8_str();
	std::string text(utf8.data(), utf8.length());
	// line endings become carriage returns, as if Enter had been pressed
	std::string normalized;
	for (size_t i = 0; i < text.size(); i++) {
		if (text[i] == '\r' && i + 1 < text.size() && text[i + 1] == '\n') continue;
		normalized += text[i] == '\n' ? '\r' : text[i];
	}
	if (screen.bracketedPaste()) {
		// the pasted text must not be able to end the paste early
		size_t at;
		while ((at = normalized.find(PASTE_END)) != std::string::npos) normalized.erase(at, PASTE_END.size());
		normalized = std::string(PASTE_START) + normalized + std::string(PASTE_END);
	}
	type(normalized);
}

void TerminalPane::clearScrollback() {
	screen.clearScrollback();
	selection.active = false;
	Refresh(false);
}
