#ifndef MYTERMINAL_LINEBUFFER_H
#define MYTERMINAL_LINEBUFFER_H

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "widgets/terminal/core/layers/Screen.h"
#include "widgets/terminal/core/values/Cell.h"

class LineBuffer : public Screen {
public:
	LineBuffer(int rows, int cols);

	void putChar(char32_t c, int columns) override;
	void combineChar(char32_t mark) override;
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

	using Row = std::pair<std::size_t, std::size_t>;

	std::optional<Row> screenTop() const;
	bool rowAbove(Row &row) const;
	bool rowBelow(Row &row) const;
	bool rowExists(const Row &row) const;
	const Cell *cellAtRow(const Row &row, int col) const;
	Row cursorRow() const;
	Row clampRow(Row row) const;
	std::size_t revision() const;
	std::size_t historyEpoch() const;

private:
	struct Line {
		std::vector<Cell> cells;
		std::size_t wide_cells = 0;
	};

	bool pendingWrapActive() const;
	std::size_t cursorSegment() const;
	std::size_t cursorColumn() const;
	std::size_t segmentEnd(std::size_t line, std::size_t begin) const;
	std::size_t segmentBegin(std::size_t line, std::size_t segment) const;
	std::size_t segmentOf(std::size_t line, std::size_t offset) const;
	std::size_t contentRows(std::size_t line) const;
	std::size_t lineRows(std::size_t line) const;
	const std::vector<std::optional<Row>> &layout() const;
	void markDirty();
	void setCell(std::size_t line, std::size_t offset, const Cell &cell);
	void recountWide(std::size_t line);
	void breakWide(std::size_t line, std::size_t offset);
	void truncateLine(std::size_t line, std::size_t length);
	void blankRange(std::size_t line, std::size_t begin, std::size_t end);
	void appendEmptyLines(std::size_t count);

	std::vector<Line> lines;
	std::size_t width;
	std::size_t height;

	std::size_t cursor_line = 0;
	std::size_t cursor_offset = 0;
	bool pending_wrap = false;

	mutable std::vector<std::optional<Row>> visible_rows;
	mutable bool layout_dirty = true;

	std::size_t revision_count = 0;
	std::size_t history_epoch = 0;
};

#endif
