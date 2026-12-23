#include "backend.h"

#include <algorithm>

int RenderGrid::getRenderGridHeight() {
	return render_grid_height; 
}	

int RenderGrid::getRenderGridWidth() {
	return render_grid_width;
}	

Cell *RenderGrid::getRenderGridElement(int row, int col) {
	int new_row = row + render_grid->getRowTop();

	return render_grid->getGridElement(new_row, col);	
}	

void RenderGrid::getRenderGridDimensions(int *height, int *width) {
	*height = render_grid->getNumRows();	
	*width = render_grid->getNumCols();
}	

void RenderGrid::getRenderGridCaret(int *row, int *col) {
	*row = render_caret_y; 
	*col = render_caret_x;
}	

void RenderGrid::moveRenderCaret(int row, int col) {
	render_caret_x = col; 
	render_caret_y = row;

	render_grid->moveCaret(row, col);	
}	

void RenderGrid::setRenderGridElement(PtyData *data) {
	switch (data->type) {
		case PRINTABLE:
			setPrintable(data);
			break;
		case BACKSPACE:
			setBackspace();
			break;
		case TAB:
			setTab();
			break;
		case BELL:
			break;
		case CARRIAGE:
			setCarriage();
			break;
		case NEWLINE:
			setNewline();
			break;
		case ESCAPE:
			break;
		case ANSI:
			setAnsi(data);
			break;
	}
}	

void RenderGrid::setPrintable(PtyData *data) {
	render_grid->setGridElement(data->keycode);
	render_grid->incCaretX(1);
	render_caret_x = (render_caret_x + 1) % render_grid_width;

	if (render_grid->getCaretX() == render_grid->getNumCols()) {
		render_grid->zeroCaretX();
		setNewline();
		render_grid->setLineBreak();
	}	
}	

void RenderGrid::setBackspace() {
	render_grid->decCaretX(1);
	render_caret_x--;
}	

void RenderGrid::setTab() {
	render_grid->incCaretX(4);
}	

void RenderGrid::setCarriage() {
	render_grid->zeroCaretX();
	render_caret_x = 0;
}	

void RenderGrid::setNewline() {
	render_grid->incCaretY(1); 
	render_caret_y = std::min(render_grid_height - 1, ++render_caret_y);
	if (render_grid->getCaretY() == 
			render_grid->getNumRows()) {
		render_grid->addNewLine(true);
	}
}	

void RenderGrid::formatRawData(std::deque<PtyData> *queue) {
	while (!queue->empty()) {
		PtyData data = queue->at(0);
		setRenderGridElement(&data);
		queue->pop_front();
	}
}	

void RenderGrid::resizeRenderGrid(int rows, int cols) {
	render_grid_height = rows; 
	render_grid_width = cols;

	main_grid.resizeGrid(rows, cols); 
	alt_grid.resizeGrid(rows, cols); 
}	
