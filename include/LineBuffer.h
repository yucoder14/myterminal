#ifndef MYTERMINAL_LINEBUFFER_H
#define MYTERMINAL_LINEBUFFER_H

#include <utility>
#include <vector>

#include "Cell.h"
#include "Screen.h"

class LineBuffer : public Screen {
public:
	LineBuffer(int rows, int cols);

	void putChar(char c) override;
	void lineFeed() override;
	void carriageReturn() override;
	void backspace() override;
	void moveCursor(int row, int col) override;
	void eraseInLine(int mode) override;
	void eraseInDisplay(int mode) override;
	void deleteChars(int count) override;

	const Cell *cellAt(int row, int col) const override;
	void cursor(int &row, int &col) const override;
	void resize(int rows, int cols) override;

private:
	bool pendingWrapActive() const;
	int cursorSegment() const;
	int cursorColumn() const;
	int contentRows(int line) const;
	int lineRows(int line) const;
	const std::vector<std::pair<int, int>> &layout() const;
	void blankRange(int line, int begin, int end);
	void appendEmptyLines(int count);

	std::vector<std::vector<Cell>> lines;
	int width;
	int height;

	int cursor_line = 0;
	int cursor_offset = 0;
	bool pending_wrap = false;

	mutable std::vector<std::pair<int, int>> visible_rows;
	mutable bool layout_dirty = true;
};

#endif
