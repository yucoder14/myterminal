#ifndef MYTERMINAL_GRID_H
#define MYTERMINAL_GRID_H

#include <cstddef>
#include <vector>

#include "widgets/terminal/core/layers/Screen.h"
#include "widgets/terminal/core/values/Cell.h"

class Grid : public Screen {
public:
	Grid(int rows, int cols);

	void putChar(char32_t c, int columns) override;
	void combineChar(char32_t mark) override;
	void lineFeed() override;
	void reverseIndex() override;
	void carriageReturn() override;
	void backspace() override;
	void moveCursor(int row, int col) override;
	void eraseInLine(EraseMode mode) override;
	void eraseInDisplay(EraseMode mode) override;
	void deleteChars(std::size_t count) override;
	void insertChars(std::size_t count) override;
	void eraseChars(std::size_t count) override;
	void setScrollRegion(int top, int bottom) override;
	void insertRows(std::size_t count) override;
	void deleteRows(std::size_t count) override;
	void scrollRegionUp(std::size_t count) override;
	void scrollRegionDown(std::size_t count) override;

	const Cell *cellAt(int row, int col) const override;
	void cursor(int &row, int &col) const override;
	void resize(int rows, int cols) override;
	int rowCount() const override;

private:
	int regionCount(int top, std::size_t count) const;
	void shiftUp(int top, std::size_t count);
	void shiftDown(int top, std::size_t count);
	void clearRow(int row, int begin, int end);
	void breakWide(int row, int col);

	std::vector<std::vector<Cell>> cells;
	int num_rows;
	int num_cols;

	int top_margin = 0;
	int bottom_margin;

	int cursor_row = 0;
	int cursor_col = 0;
	bool pending_wrap = false;
};

#endif
