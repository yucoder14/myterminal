#ifndef MYTERMINAL_TERMINAL_H
#define MYTERMINAL_TERMINAL_H

#include <deque>
#include <string>
#include <vector>

#include "widgets/terminal/core/layers/RenderGrid.h"
#include "widgets/terminal/core/layers/Viewport.h"
#include "widgets/terminal/core/parsers/PtyParser.h"
#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Keys.h"
#include "widgets/terminal/core/values/Mouse.h"
#include "widgets/terminal/core/values/Tokens.h"

class Terminal {
public:
	Terminal(int rows, int cols);
	Terminal(const Terminal &) = delete;
	Terminal &operator=(const Terminal &) = delete;

	std::string feed(const std::vector<char> &bytes);
	int rows() const;
	int cols() const;
	bool resize(int rows, int cols);

	const Cell *cellAt(int row, int col) const;
	bool cursor(int &row, int &col) const;

	std::string typeText(char32_t c);
	std::string typeArrow(Arrow arrow);
	std::string wheel(int rows, const MousePointer &pointer);
	bool mouseReporting() const;
	std::string mouseButton(MouseButton button, const MousePointer &pointer, bool release);
	std::string mouseMotion(MouseButton held, const MousePointer &pointer);
	std::string focus(bool gained);

private:
	std::string arrowBytes(Arrow arrow) const;
	std::string mouseReport(MouseButton button, const MousePointer &pointer, bool release, bool motion) const;

	PtyParser parser;
	std::deque<PtyData> raw_data;
	RenderGrid grid;
	Viewport viewport{grid};
	int last_mouse_row = -1;
	int last_mouse_col = -1;
};

#endif
