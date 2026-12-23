#include "backend.h"

Cell *Grid::getGridElement(int row, int col) {
	return &grid.at(row).at(col);
}	

int Grid::getCaretX() {
	return caret_x; 
}	

int Grid::getCaretY() {
	return caret_y;
}	

int Grid::getRowTop() {
	return row_top;
}	

int Grid::getNumRows() {
	return grid.size();
}	

int Grid::getNumCols() {
	return grid.at(0).size();
}	

std::vector<Cell> *Grid::getRowAtCaret() {
	return &grid.at(caret_y);
}	

bool Grid::isNull(int row, int col) {
	return grid.at(row).at(col).keycode == '\0';
}	

void Grid::setGridElement(char data) {
	grid.at(caret_y).at(caret_x).keycode = data;	
}	

void Grid::clearCell(int row, int col) {
	grid.at(row).at(col).line_break = false;
	grid.at(row).at(col).keycode = '\0';
}	

void Grid::setLineBreak() {
	grid.at(caret_y).at(caret_x).line_break = true; 
}	

void Grid::zeroCaretX() {
	caret_x = 0;
}	

void Grid::zeroCaretY() {
	caret_y = 0;
}	

void Grid::incCaretX(int inc) {
	caret_x += inc;
}	

void Grid::incCaretY(int inc) {
	caret_y += inc;
}	

void Grid::decCaretX(int dec) {
	caret_x -= dec;
}	

void Grid::decCaretY(int dec) {
	caret_y -= dec;
}	

void Grid::moveCaret(int row, int col) {
	caret_x = col;
	caret_y = row + row_top;
}	

void Grid::incRowTop(int num_rows) {
	row_top += num_rows;
}	

void Grid::addNewLine(bool add_top) {
	std::vector<Cell> newline;
	newline.resize(getNumCols());
	grid.push_back(newline);
	if (add_top) {
		row_top++;
	}	
}	

void Grid::resizeGrid(int rows, int cols) {
	grid.resize(rows, std::vector<Cell>(cols));
}	
