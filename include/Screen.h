#ifndef MYTERMINAL_SCREEN_H
#define MYTERMINAL_SCREEN_H

#include <cstddef>

#include "Cell.h"
#include "ParsedAnsi.h"
#include "PtyData.h"

class Screen {
public:
	virtual ~Screen() = default;

	virtual void putChar(char c) = 0;
	virtual void lineFeed() = 0;
	virtual void carriageReturn() = 0;
	virtual void backspace() = 0;
	virtual void moveCursor(int row, int col) = 0;
	virtual void eraseInLine(int mode) = 0;
	virtual void eraseInDisplay(int mode) = 0;
	virtual void deleteChars(int count) = 0;

	virtual const Cell *cellAt(int row, int col) const = 0;
	virtual void cursor(int &row, int &col) const = 0;
	virtual void resize(int rows, int cols) = 0;

	void onPrintable(const PtyData &token);
	void onBackspace(const PtyData &token);
	void onTab(const PtyData &token);
	void onCarriageReturn(const PtyData &token);
	void onNewline(const PtyData &token);

	void cursorUp(const ParsedAnsi &csi);
	void cursorDown(const ParsedAnsi &csi);
	void cursorForward(const ParsedAnsi &csi);
	void cursorBackward(const ParsedAnsi &csi);
	void cursorToColumn(const ParsedAnsi &csi);
	void cursorToRow(const ParsedAnsi &csi);
	void cursorToPosition(const ParsedAnsi &csi);
	void eraseDisplay(const ParsedAnsi &csi);
	void eraseLine(const ParsedAnsi &csi);
	void deleteCharacters(const ParsedAnsi &csi);

protected:
	static int argOr(const ParsedAnsi &csi, std::size_t index, int fallback);
	static int count(const ParsedAnsi &csi);
	static int position(const ParsedAnsi &csi, std::size_t index);
};

#endif
