#ifndef MYTERMINAL_BACKEND_H
#define MYTERMINAL_BACKEND_H

#include <deque>
#include <vector>

#include "ptyData.h"

struct Cell {
	char keycode = 0;
	bool line_break = false;
};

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

class RenderGrid {
public:
	RenderGrid(int rows, int cols) {
		main_grid.resizeGrid(rows, cols);
		alt_grid.resizeGrid(rows, cols);
		render_grid_height = rows;
		render_grid_width = cols;
		render_grid = &main_grid;
	}

	int getRenderGridHeight();
	int getRenderGridWidth();
	Cell *getRenderGridElement(int row, int col);
	void getRenderGridDimensions(int *height, int *width);
	void getRenderGridCaret(int *row, int *col);

	void moveRenderCaret(int row, int col);
	void setRenderGridElement(PtyData *data);
	void setPrintable(PtyData *data);
	void setBackspace();
	void setTab();
	void setCarriage();
	void setNewline();
	void setEscape();

	void eraseScreen(int arg);
	void eraseLine(int arg);
	void setPrivateMode(int arg);
	void unsetPrivateMode(int arg);
	void deleteCharacters(int arg);
	void setAnsi(PtyData *ansi);

	void formatRawData(std::deque<PtyData> *queue);
	void resizeRenderGrid(int rows, int cols);

private:
	Grid main_grid = Grid(0, 0);
	Grid alt_grid = Grid(0, 0);
	Grid *render_grid;

	int render_caret_x, render_caret_y;
	int render_caret_x_prev, render_caret_y_prev;

	int render_grid_height, render_grid_width;

};

#endif
