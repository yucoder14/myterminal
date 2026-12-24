#ifndef MYTERMINAL_VIEWPORT_H
#define MYTERMINAL_VIEWPORT_H

#include <cstddef>
#include <optional>
#include <vector>

#include "widgets/terminal/core/layers/LineBuffer.h"
#include "widgets/terminal/core/layers/RenderGrid.h"
#include "widgets/terminal/core/values/Cell.h"

class Viewport {
public:
	explicit Viewport(const RenderGrid &grid);
	Viewport(const Viewport &) = delete;
	Viewport &operator=(const Viewport &) = delete;

	const Cell *cellAt(int row, int col) const;
	void cursor(int &row, int &col) const;
	void scroll(int rows);
	void scrollToBottom();
	void update();

private:
	bool followsBottom() const;
	const std::vector<std::optional<LineBuffer::Row>> &rows() const;

	const RenderGrid &render_grid;
	std::optional<LineBuffer::Row> top;
	std::size_t seen_epoch = 0;

	mutable std::vector<std::optional<LineBuffer::Row>> view_rows;
	mutable std::optional<LineBuffer::Row> cached_top;
	mutable std::size_t cached_revision = 0;
	mutable bool cache_valid = false;
};

#endif
