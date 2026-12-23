#ifndef MYTERMINAL_VIEWPORT_H
#define MYTERMINAL_VIEWPORT_H

#include <cstddef>
#include <optional>
#include <vector>

#include "layers/LineBuffer.h"
#include "layers/RenderGrid.h"
#include "values/Cell.h"

class Viewport {
public:
	Viewport(int rows, int cols);
	Viewport(const Viewport &) = delete;
	Viewport &operator=(const Viewport &) = delete;

	RenderGrid &grid();
	const RenderGrid &grid() const;

	const Cell *cellAt(int row, int col) const;
	void cursor(int &row, int &col) const;
	void scroll(int rows);
	void scrollToBottom();
	void resize(int rows, int cols);
	void update();

private:
	bool followsBottom() const;
	const std::vector<std::optional<LineBuffer::Row>> &rows() const;

	RenderGrid render_grid;
	std::optional<LineBuffer::Row> top;
	std::size_t seen_epoch = 0;

	mutable std::vector<std::optional<LineBuffer::Row>> view_rows;
	mutable std::optional<LineBuffer::Row> cached_top;
	mutable std::size_t cached_revision = 0;
	mutable bool cache_valid = false;
};

#endif
