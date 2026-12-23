#include "layers/Screen.h"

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
	moveCursor(row - csi.count(), col);
}

void Screen::cursorDown(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row + csi.count(), col);
}

void Screen::cursorForward(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row, col + csi.count());
}

void Screen::cursorBackward(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row, col - csi.count());
}

void Screen::cursorToColumn(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(row, csi.position(0));
}

void Screen::cursorToRow(const ParsedAnsi &csi) {
	int row, col;
	cursor(row, col);
	moveCursor(csi.position(0), col);
}

void Screen::cursorToPosition(const ParsedAnsi &csi) {
	moveCursor(csi.position(0), csi.position(1));
}

void Screen::eraseDisplay(const ParsedAnsi &csi) {
	eraseInDisplay(static_cast<EraseMode>(csi.arg(0, 0)));
}

void Screen::eraseLine(const ParsedAnsi &csi) {
	eraseInLine(static_cast<EraseMode>(csi.arg(0, 0)));
}

void Screen::deleteCharacters(const ParsedAnsi &csi) {
	deleteChars(static_cast<std::size_t>(csi.count()));
}
