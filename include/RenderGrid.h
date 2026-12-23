#ifndef MYTERMINAL_RENDERGRID_H
#define MYTERMINAL_RENDERGRID_H

#include <deque>

#include "Cell.h"
#include "Grid.h"
#include "PtyData.h"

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
	Cell &getRenderGridElement(int row, int col);
	void getRenderGridDimensions(int &height, int &width);
	void getRenderGridCaret(int &row, int &col);

	void moveRenderCaret(int row, int col);
	void setRenderGridElement(const PtyData &data);
	void setPrintable(const PtyData &data);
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
	void setAnsi(const PtyData &ansi);

	void formatRawData(std::deque<PtyData> &queue);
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
