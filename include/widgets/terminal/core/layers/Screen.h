#ifndef MYTERMINAL_SCREEN_H
#define MYTERMINAL_SCREEN_H

#include <cstddef>

#include "widgets/terminal/core/parsers/ParsedAnsi.h"
#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Commands.h"
#include "widgets/terminal/core/values/Tokens.h"

class Screen {
public:
	virtual ~Screen() = default;

	virtual void putChar(char32_t c, int columns) = 0;
	virtual void combineChar(char32_t mark) = 0;
	virtual void lineFeed() = 0;
	virtual void reverseIndex() = 0;
	virtual void carriageReturn() = 0;
	virtual void backspace() = 0;
	virtual void moveCursor(int row, int col) = 0;
	virtual void eraseInLine(EraseMode mode) = 0;
	virtual void eraseInDisplay(EraseMode mode) = 0;
	virtual void deleteChars(std::size_t count) = 0;
	virtual void insertChars(std::size_t count) = 0;
	virtual void eraseChars(std::size_t count) = 0;
	virtual void setScrollRegion(int top, int bottom) = 0;
	virtual void insertRows(std::size_t count) = 0;
	virtual void deleteRows(std::size_t count) = 0;
	virtual void scrollRegionUp(std::size_t count) = 0;
	virtual void scrollRegionDown(std::size_t count) = 0;

	virtual const Cell *cellAt(int row, int col) const = 0;
	virtual void cursor(int &row, int &col) const = 0;
	virtual void resize(int rows, int cols) = 0;
	virtual int rowCount() const = 0;

	void setPen(const Style &style);

	void onPrintable(const PtyData &token);
	void onBackspace(const PtyData &token);
	void onTab(const PtyData &token);
	void onCarriageReturn(const PtyData &token);
	void onNewline(const PtyData &token);
	void onEscape(const PtyData &token);

	void cursorUp(const ParsedAnsi &csi);
	void cursorDown(const ParsedAnsi &csi);
	void cursorForward(const ParsedAnsi &csi);
	void cursorBackward(const ParsedAnsi &csi);
	void cursorToColumn(const ParsedAnsi &csi);
	void cursorToRow(const ParsedAnsi &csi);
	void cursorToPosition(const ParsedAnsi &csi);
	void eraseDisplay(const ParsedAnsi &csi);
	void eraseLine(const ParsedAnsi &csi);
	void deleteCharacters(const ParsedAnsi &csi);
	void insertCharacters(const ParsedAnsi &csi);
	void eraseCharacters(const ParsedAnsi &csi);
	void setMargins(const ParsedAnsi &csi);
	void insertLines(const ParsedAnsi &csi);
	void deleteLines(const ParsedAnsi &csi);
	void scrollContentUp(const ParsedAnsi &csi);
	void scrollContentDown(const ParsedAnsi &csi);

protected:
	const Style &getPen() const;
	Cell blankCell() const;

private:
	Style pen;
	int saved_row = 0;
	int saved_col = 0;
};

#endif
