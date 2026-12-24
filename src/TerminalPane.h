#pragma once

#include <functional>
#include <memory>
#include <string>
#include <string_view>

#include <wx/font.h>
#include <wx/timer.h>
#include <wx/window.h>

#include "PtyParser.h"
#include "Screen.h"
#include "Shell.h"

class wxGraphicsContext;

/*
	TerminalPane is the widget for one terminal: it owns a Shell, a Screen
	and a PtyParser, draws the screen, and turns keys and mouse events into
	bytes for the shell.

	Typed text and pastes are not written to the shell directly: they go to
	onInput, so the tab can send them to every synchronized pane. Mouse
	reports, focus reports and replies to queries go only to this pane's shell.
*/
class TerminalPane : public wxWindow {
public:
	TerminalPane(wxWindow *parent, const std::string &workingDirectory);
	~TerminalPane() override;

	std::function<void(TerminalPane *, const std::string &)> onInput;
	std::function<void(TerminalPane *, bool toggleSelection)> onClicked;
	std::function<void(TerminalPane *)> onFocused;
	std::function<void(TerminalPane *)> onTitleChanged;
	std::function<void(TerminalPane *)> onExit;

	void sendToShell(std::string_view bytes);
	std::string title() const;
	std::string currentDirectory() const { return shell->currentDirectory(); }
	bool hasFocus() const { return focused; }
	const Screen &terminalScreen() const { return screen; }

	bool hasSelection() const { return selection.active; }
	void copySelection();
	void paste();
	void clearScrollback();

private:
	struct Selection {
		bool active = false;
		// rows are absolute rows plus the dropped-line count when they were taken
		long long anchorRow = 0, endRow = 0;
		int anchorCol = 0, endCol = 0;
		int unit = 1; // 1 characters, 2 words, 3 lines
	};
	struct CellPos {
		int row, col;
	};

	void OnPaint(wxPaintEvent &event);
	void OnSize(wxSizeEvent &event);
	void OnTimer(wxTimerEvent &event);
	void OnKeyDown(wxKeyEvent &event);
	void OnChar(wxKeyEvent &event);
	void OnMouse(wxMouseEvent &event);
	void OnWheel(wxMouseEvent &event);
	void OnFocus(wxFocusEvent &event);
	void OnBlur(wxFocusEvent &event);
	void OnCaptureLost(wxMouseCaptureLostEvent &event);

	void measureFont();
	void resizeToWindow();
	void drawRow(wxGraphicsContext &gc, int row);
	void drawCursor(wxGraphicsContext &gc);
	wxFont &fontFor(uint16_t attrs);

	void type(const std::string &bytes);
	std::string cursorKey(char final, int modifiers) const;

	CellPos cellAt(int x, int y) const;
	bool reportsMouse(const wxMouseEvent &event) const;
	void sendMouseReport(int button, bool press, bool motion, CellPos cell, const wxMouseEvent &event);
	void showContextMenu(const wxPoint &position);

	void startSelection(CellPos cell, int clicks);
	void extendSelection(CellPos cell);
	bool selected(long long absoluteRow, int col) const;
	void normalizedSelection(long long &startRow, int &startCol, long long &endRow, int &endCol) const;
	void expandToWord(long long absoluteRow, int &startCol, int &endCol) const;

	std::unique_ptr<Shell> shell;
	Screen screen;
	PtyParser parser;
	wxTimer timer;

	wxFont regularFont, boldFont, italicFont, boldItalicFont;
	double cellWidth = 8, cellHeight = 16, fontAscent = 12;

	bool focused = false;
	bool needsRepaint = false;
	wxLongLong syncStarted = 0;
	bool exited = false;
	bool wasAltScreen = false;

	Selection selection;
	bool selecting = false;
	int pressedButton = -1;
	CellPos lastMouseCell{-1, -1};
	wxLongLong lastClickTime = 0;
	CellPos lastClickCell{-1, -1};
	int clickCount = 0;
	int wheelRemainder = 0;
};

inline constexpr int FONT_SIZE = 13;
inline constexpr const char *FONT_FACE = "Menlo";
// how often the pane checks the pty for output
inline constexpr int POLL_INTERVAL_MS = 8;
// most bytes handled before the pane repaints
inline constexpr size_t MAX_READ_PER_TICK = 1 << 20;
// longest a program can hold a frame back with synchronized output (mode 2026)
inline constexpr long SYNC_TIMEOUT_MS = 150;
// characters that end a word for double-click selection
inline constexpr std::u32string_view WORD_SEPARATORS = U" \t()[]{}<>'\"`|,;:";
