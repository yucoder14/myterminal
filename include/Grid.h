#ifndef MYTERMINAL_GRID_H
#define MYTERMINAL_GRID_H

#include <vector>

#include "Cell.h"

class Grid {
public:
	Grid(int rows, int cols) {
		grid.resize(rows, std::vector<Cell>(cols));
		screen_height = rows;
		screen_width = cols;
		caret_x = 0;
		caret_y = 0;
		row_top = 0;
	}

	Cell *getGridElement(int row, int col);
	int getCaretX();
	int getCaretY();
	int getRowTop();
	int getNumRows();
	int getNumCols();
	std::vector<Cell> *getRowAtCaret();

	bool isNull(int row, int col);

	void setGridElement(char data);
	void clearCell(int row, int col);
	void setLineBreak();

	void zeroCaretX();
	void zeroCaretY();
	void incCaretX(int inc);
	void incCaretY(int inc);
	void decCaretX(int dec);
	void decCaretY(int dec);
	void moveCaret(int row, int col);

	void incRowTop(int num_rows);
	void addNewLine(bool add_top);
	void resizeGrid(int rows, int cols);
private:
	std::vector<std::vector<Cell>> grid;
	int caret_x, caret_y;
	int screen_height, screen_width;
	int row_top;
};

#endif
