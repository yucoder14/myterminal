#ifndef MYTERMINAL_SCREEN_H
#define MYTERMINAL_SCREEN_H

#include "Cell.h"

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
};

#endif
