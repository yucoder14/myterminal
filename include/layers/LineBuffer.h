#ifndef MYTERMINAL_LINEBUFFER_H
#define MYTERMINAL_LINEBUFFER_H

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "layers/Screen.h"
#include "values/Cell.h"

class LineBuffer : public Screen {
public:
	LineBuffer(int rows, int cols);

	void putChar(char c) override;
	void lineFeed() override;
	void reverseIndex() override;
	void carriageReturn() override;
	void backspace() override;
	void moveCursor(int row, int col) override;
	void eraseInLine(EraseMode mode) override;
	void eraseInDisplay(EraseMode mode) override;
	void deleteChars(std::size_t count) override;
	void insertChars(std::size_t count) override;
	void eraseChars(std::size_t count) override;
	void setScrollRegion(int top, int bottom) override;
	void insertRows(std::size_t count) override;
	void deleteRows(std::size_t count) override;
	void scrollRegionUp(std::size_t count) override;
	void scrollRegionDown(std::size_t count) override;

	const Cell *cellAt(int row, int col) const override;
	void cursor(int &row, int &col) const override;
	void resize(int rows, int cols) override;
	int rowCount() const override;

	void viewCursor(int &row, int &col) const;
	void scrollView(int rows);
	void scrollViewToBottom();

private:
	using Row = std::pair<std::size_t, std::size_t>;

	bool pendingWrapActive() const;
	std::size_t cursorSegment() const;
	std::size_t cursorColumn() const;
	std::size_t contentRows(std::size_t line) const;
	std::size_t lineRows(std::size_t line) const;
	const std::vector<std::optional<Row>> &layout() const;
	const std::vector<std::optional<Row>> &viewport() const;
	bool followsBottom() const;
	void markDirty();
	void blankRange(std::size_t line, std::size_t begin, std::size_t end);
	void appendEmptyLines(std::size_t count);

	std::vector<std::vector<Cell>> lines;
	std::size_t width;
	std::size_t height;

	std::size_t cursor_line = 0;
	std::size_t cursor_offset = 0;
	bool pending_wrap = false;

	mutable std::vector<std::optional<Row>> visible_rows;
	mutable bool layout_dirty = true;

	std::optional<Row> view_top;
	mutable std::vector<std::optional<Row>> view_rows;
	mutable bool view_dirty = true;
};

#endif
