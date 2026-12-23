#include "Screen.h"

#include <algorithm>

int Screen::argOr(const ParsedAnsi &csi, std::size_t index, int fallback) {
	return index < csi.args.size() ? csi.args[index] : fallback;
}

int Screen::count(const ParsedAnsi &csi) {
	return std::max(1, argOr(csi, 0, 1));
}

int Screen::position(const ParsedAnsi &csi, std::size_t index) {
	return std::max(1, argOr(csi, index, 1)) - 1;
}

void Screen::onPrintable(const PtyData &token) {
	putChar(token.keycode);
}

void Screen::onBackspace(const PtyData &) {
	backspace();
}

void Screen::onTab(const PtyData &) {
	int row, col;
	cursor(row, col);
	moveCursor(row, (col / 8 + 1) * 8);
}

void Screen::onCarriageReturn(const PtyData &) {
	carriageReturn();
}

void Screen::onNewline(const PtyData &) {
	lineFeed();
}

void Screen::cursorUp(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row - count(csi), col);
}

void Screen::cursorDown(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row + count(csi), col);
}

void Screen::cursorForward(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row, col + count(csi));
}

void Screen::cursorBackward(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row, col - count(csi));
}

void Screen::cursorToColumn(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row, position(csi, 0));
}

void Screen::cursorToRow(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(position(csi, 0), col);
}

void Screen::cursorToPosition(const ParsedAnsi &csi) {
	moveCursor(position(csi, 0), position(csi, 1));
}

void Screen::eraseDisplay(const ParsedAnsi &csi) {
	eraseInDisplay(argOr(csi, 0, 0));
}

void Screen::eraseLine(const ParsedAnsi &csi) {
	eraseInLine(argOr(csi, 0, 0));
}

void Screen::deleteCharacters(const ParsedAnsi &csi) {
	deleteChars(count(csi));
}
