#include <algorithm>
#include <cstddef>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "layers/Grid.h"
#include "values/Cell.h"
#include "values/EraseMode.h"

int main() {
	std::string line;
	std::unique_ptr<Grid> grid;
	int rows = 0;
	int cols = 0;

	while (std::getline(std::cin, line)) {
		std::istringstream words(line);
		std::string op;
		if (!(words >> op)) {
			continue;
		}

		if (op == "init" || op == "resize") {
			int r = 0;
			int c = 0;
			words >> r >> c;
			rows = std::max(1, r);
			cols = std::max(1, c);
			if (op == "init") {
				grid = std::make_unique<Grid>(r, c);
			} else {
				grid->resize(r, c);
			}
		} else if (op == "put") {
			int byte = 0;
			words >> byte;
			grid->putChar(static_cast<char>(byte));
		} else if (op == "lf") {
			grid->lineFeed();
		} else if (op == "ri") {
			grid->reverseIndex();
		} else if (op == "cr") {
			grid->carriageReturn();
		} else if (op == "bs") {
			grid->backspace();
		} else if (op == "move") {
			int r = 0;
			int c = 0;
			words >> r >> c;
			grid->moveCursor(r, c);
		} else if (op == "el" || op == "ed") {
			int mode = 0;
			words >> mode;
			if (op == "el") {
				grid->eraseInLine(static_cast<EraseMode>(mode));
			} else {
				grid->eraseInDisplay(static_cast<EraseMode>(mode));
			}
		} else if (op == "dch") {
			std::size_t count = 0;
			words >> count;
			grid->deleteChars(count);
		} else {
			std::cerr << "unknown op: " << line << "\n";
			return 1;
		}
	}

	if (!grid) {
		std::cerr << "empty input\n";
		return 1;
	}

	int cursor_row = 0;
	int cursor_col = 0;
	grid->cursor(cursor_row, cursor_col);
	std::cout << rows << " " << cols << " " << cursor_row << " " << cursor_col << "\n";
	for (int row = 0; row < rows; row++) {
		for (int col = 0; col < cols; col++) {
			const Cell *cell = grid->cellAt(row, col);
			int keycode = cell ? static_cast<unsigned char>(cell->keycode) : 0;
			std::cout << (col > 0 ? " " : "") << keycode;
		}
		std::cout << "\n";
	}
	return 0;
}
