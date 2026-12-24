#include "widgets/terminal/core/layers/Screen.h"

#include "widgets/terminal/core/parsers/Utf8Codec.h"
#include "widgets/terminal/core/values/Commands.h"

void Screen::setPen(const Style &style) {
	pen = style;
}

const Style &Screen::getPen() const {
	return pen;
}

Cell Screen::blankCell() const {
	Cell blank;
	blank.style.background = pen.background;
	return blank;
}

void Screen::onPrintable(const PtyData &token) {
	int columns = Utf8Codec::width(token.keycode);
	if (columns == 0) {
		combineChar(token.keycode);
	} else {
		putChar(token.keycode, columns);
	}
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

void Screen::onEscape(const PtyData &token) {
	if (token.ansicode.size() != 1) {
		return;
	}
	switch (static_cast<EscapeCommand>(token.ansicode[0])) {
		case EscapeCommand::SAVE_CURSOR:
			cursor(saved_row, saved_col);
			break;
		case EscapeCommand::RESTORE_CURSOR:
			moveCursor(saved_row, saved_col);
			break;
		case EscapeCommand::INDEX:
			lineFeed();
			break;
		case EscapeCommand::NEXT_LINE:
			carriageReturn();
			lineFeed();
			break;
		case EscapeCommand::REVERSE_INDEX:
			reverseIndex();
			break;
		default:
			break;
	}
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

void Screen::insertCharacters(const ParsedAnsi &csi) {
	insertChars(static_cast<std::size_t>(csi.count()));
}

void Screen::eraseCharacters(const ParsedAnsi &csi) {
	eraseChars(static_cast<std::size_t>(csi.count()));
}

void Screen::setMargins(const ParsedAnsi &csi) {
	int bottom = csi.arg(1, 0);
	setScrollRegion(csi.position(0), bottom > 0 ? bottom - 1 : rowCount() - 1);
}

void Screen::insertLines(const ParsedAnsi &csi) {
	insertRows(static_cast<std::size_t>(csi.count()));
}

void Screen::deleteLines(const ParsedAnsi &csi) {
	deleteRows(static_cast<std::size_t>(csi.count()));
}

void Screen::scrollContentUp(const ParsedAnsi &csi) {
	scrollRegionUp(static_cast<std::size_t>(csi.count()));
}

void Screen::scrollContentDown(const ParsedAnsi &csi) {
	scrollRegionDown(static_cast<std::size_t>(csi.count()));
}
