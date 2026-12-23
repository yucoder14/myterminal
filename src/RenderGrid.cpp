#include "RenderGrid.h"

#include <algorithm>
#include <iostream>
#include <string>

#include "ParsedAnsi.h"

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
		case PtyDataType::PRINTABLE:
			setPrintable(data);
			break;
		case PtyDataType::BACKSPACE:
			setBackspace();
			break;
		case PtyDataType::TAB:
			setTab();
			break;
		case PtyDataType::BELL:
			break;
		case PtyDataType::CARRIAGE:
			setCarriage();
			break;
		case PtyDataType::NEWLINE:
			setNewline();
			break;
		case PtyDataType::ESCAPE:
			break;
		case PtyDataType::ANSI:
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

void RenderGrid::setAnsi(PtyData *ansi) {
	std::string str(ansi->ansicode.begin(), ansi->ansicode.end());
	ParsedAnsi parsed_ansi = parseAnsiString(str); 
	int arg, row, col;

	if (parsed_ansi.private_mode) {
		switch (parsed_ansi.mode) {	
			case 'h':
				arg = parsed_ansi.args[0];
				setPrivateMode(arg);
				break;
			case 'l': 
				arg = parsed_ansi.args[0];
				unsetPrivateMode(arg);
				break;
		}	

		return;
	}	

	switch (parsed_ansi.mode) {
		case 'C':
			arg = (parsed_ansi.args.empty()) ? 1 : parsed_ansi.args[0];
			render_grid->incCaretX(arg);
			render_caret_x += arg;		
			break;
		case 'H':
			row = (parsed_ansi.args.empty()) ? 0 : parsed_ansi.args[0] - 1;
			col = (parsed_ansi.args.empty()) ? 0 : parsed_ansi.args[1] - 1;
			moveRenderCaret(row, col);
			break;
		case 'J':
			arg = (parsed_ansi.args.empty()) ? 0 :  parsed_ansi.args[0];
			eraseScreen(arg);
			break;
		case 'K':
			arg = (parsed_ansi.args.empty()) ? 0 :  parsed_ansi.args[0];
			eraseLine(arg);
			break;
		case 'P':
			arg = (parsed_ansi.args.empty()) ? 0 :  parsed_ansi.args[0];
			deleteCharacters(arg);
			break;
	}	
}	

void RenderGrid::eraseScreen(int arg) {
	int row, col, starting_index, ending_index;

	switch (arg) {
		case 0:
			starting_index = render_caret_y * render_grid_width + render_caret_x;
			ending_index = render_grid_height * render_grid_width;
			break;
		case 1:
			starting_index = 0;	
			ending_index = render_caret_y * render_grid_width + render_caret_x;
			break;
		case 2:
			starting_index = 0;	
			ending_index = render_grid_height * render_grid_width;
			break;
		case 3:
			return;
			break;
		default:
			return;
			break;
	}	

	for (int i = starting_index; i < ending_index; i++) {
		row = i / render_grid_width + render_grid->getRowTop(); 	
		col = i % render_grid_width;
		render_grid->clearCell(row, col);
	}	
}	

void RenderGrid::eraseLine(int arg) {
	int starting_index, ending_index, row;
	row = render_caret_y + render_grid->getRowTop();

	switch (arg) {
		case 0:
			starting_index = render_caret_x;
			ending_index = render_grid_width;
			break;
		case 1:
			starting_index = 0;
			ending_index = render_caret_x;
			break;
		case 2:
			starting_index = 0;
			ending_index = render_grid_width;
			break;
		default:
			break;
	}	

	for (int i = starting_index; i < ending_index; i++) {
		render_grid->clearCell(row, i);
	}	
}	

void RenderGrid::setPrivateMode(int arg) {
	switch(arg) { 
		case 1049:
			render_grid = &alt_grid;
			render_caret_x_prev = render_caret_x;
			render_caret_y_prev = render_caret_y;
			break;
		default: 
			break;
	}	
}	

void RenderGrid::unsetPrivateMode(int arg) {
	switch(arg) { 
		case 1049:
			render_grid = &main_grid;
			render_caret_x = render_caret_x_prev;
			render_caret_y = render_caret_y_prev;
			break;
		default: 
			break;
	}	
}	

void RenderGrid::deleteCharacters(int arg) {
	int row = render_caret_y;
	int col = render_caret_x; 

	while (!render_grid->isNull(row, col)) {
		col++;
	}	

	for (int i = col - 1; i > col - arg - 1; i--) {
		std::cout << "deleting cells: " << row << " " << i << std::endl;
		render_grid->clearCell(row, i);
	}	
}	

