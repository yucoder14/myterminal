#pragma once

#include <cstdint>
#include <deque>
#include <string>
#include <vector>

#include "values/Cell.h"
#include "values/Modes.h"
#include "values/Mouse.h"
#include "values/Tokens.h"

/*
	Screen is the terminal's model: the primary and alternate buffers, the
	scrollback, the cursor, the pen (current colours and attributes) and the
	modes programs switch on and off. PtyParser drives it through print,
	control, csi, escape and osc; the widget reads it to draw.

	Rows and columns are 0-based. An "absolute row" counts from the oldest
	scrollback line: rows 0 .. historySize()-1 are scrollback, the rest are
	the screen.
*/
class Screen {
public:
	Screen(int rows, int cols);

	// called by PtyParser
	void print(char32_t c);
	void control(char c);
	void csi(const CsiSequence &seq);
	void escape(const std::string &intermediates, char final);
	void osc(const std::string &text);

	void resize(int rows, int cols);
	int rows() const { return numRows; }
	int cols() const { return numCols; }

	// lines
	int historySize() const;
	int totalLines() const { return historySize() + numRows; }
	const Line &lineAt(int absoluteRow) const;
	const Line &visibleLine(int row) const;
	int firstVisibleRow() const { return historySize() - viewOffset; }
	uint64_t droppedLines() const { return dropped; }
	void clearScrollback();

	// scrolling the view back through history (0 = following the output)
	int scrollOffset() const { return viewOffset; }
	void scrollView(int delta);
	void resetView() { viewOffset = 0; }

	// text between two absolute positions, both inclusive
	std::string text(int startRow, int startCol, int endRow, int endCol) const;
	std::string rowText(int row) const; // a screen row, trailing blanks trimmed

	// cursor
	int cursorRow() const { return buf().row; }
	int cursorCol() const { return buf().col; }
	bool cursorVisible() const { return showCursor; }
	CursorShape cursorShape() const { return shape; }

	// modes the widget needs
	bool appCursorKeys() const { return appCursor; }
	bool bracketedPaste() const { return pasteBrackets; }
	bool focusEvents() const { return reportFocus; }
	bool altScreenActive() const { return altActive; }
	bool alternateScroll() const { return altScroll; }
	bool synchronizedOutput() const { return syncOutput; }
	MouseTracking mouseTracking() const { return mouse; }
	bool mouseSgr() const { return sgrMouse; }

	// things for the widget to pick up after feeding output
	std::string takeReplies();
	const std::string &title() const { return windowTitle; }
	bool takeTitleChanged();
	bool takeBell();

private:
	struct SavedCursor {
		int row = 0, col = 0;
		Style pen;
		bool originMode = false;
		bool g0Graphics = false;
	};
	struct Buffer {
		std::vector<Line> lines;
		int row = 0, col = 0;
		bool pendingWrap = false;
		SavedCursor saved;
	};

	Buffer &buf() { return altActive ? alternate : primary; }
	const Buffer &buf() const { return altActive ? alternate : primary; }
	Line &line(int row) { return buf().lines[row]; }

	Cell blankCell() const;
	void resizeBuffer(Buffer &b, bool keepHistory, int newRows, int newCols);
	void pushHistory(Line &&l);

	void setCursor(int row, int col);
	void moveCursorClamped(int row, int col);
	void cursorPosition(int row, int col);
	void carriageReturn();
	void lineFeed();
	void reverseIndex();
	void tabForward(int n);
	void tabBack(int n);

	void scrollUp(int n);
	void scrollDown(int n);
	void eraseCells(int row, int from, int to);
	void clearWideOverlap(int row, int col, int width);
	void eraseDisplay(int mode);
	void eraseLine(int mode);
	void insertChars(int n);
	void deleteChars(int n);
	void insertLines(int n);
	void deleteLines(int n);

	void selectGraphicRendition(const CsiSequence &seq);
	void setMode(const CsiSequence &seq, bool on);
	void setPrivateMode(int mode, bool on);
	int privateModeValue(int mode) const;
	void deviceStatus(const CsiSequence &seq);
	void setMargins(const CsiSequence &seq);
	void saveCursor();
	void restoreCursor();
	void switchScreen(bool alternateOn, bool clear);
	void softReset();
	void fullReset();

	int numRows, numCols;
	Buffer primary, alternate;
	bool altActive = false;

	std::deque<Line> scrollback;
	uint64_t dropped = 0;
	int viewOffset = 0;

	Style pen;
	int scrollTop = 0, scrollBottom = 0;
	std::vector<bool> tabStops;
	char32_t lastPrinted = BLANK_CHAR;
	bool g0Graphics = false, g1Graphics = false, shiftedOut = false;

	// modes
	bool autowrap = true;
	bool originMode = false;
	bool insertMode = false;
	bool newlineMode = false;
	bool showCursor = true;
	bool appCursor = false;
	bool appKeypad = false;
	bool pasteBrackets = false;
	bool reportFocus = false;
	bool altScroll = true;
	bool syncOutput = false;
	bool sgrMouse = false;
	MouseTracking mouse = MouseTracking::OFF;
	CursorShape shape = CursorShape::BLOCK;

	std::string replies;
	std::string windowTitle;
	bool titleChanged = false;
	bool bellRang = false;
};

// scrollback lines kept for the primary screen
inline constexpr size_t MAX_SCROLLBACK = 10000;
