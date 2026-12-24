#include <algorithm>
#include <cstddef>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>

#include "widgets/terminal/core/layers/Grid.h"
#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Commands.h"

static Color readColor(std::istringstream &words) {
	int kind = 0;
	int a = 0;
	int b = 0;
	int c = 0;
	words >> kind >> a >> b >> c;
	if (kind == 1) {
		return Color{ColorKind::INDEXED, static_cast<unsigned char>(a)};
	}
	if (kind == 2) {
		return Color{ColorKind::RGB, 0, static_cast<unsigned char>(a), static_cast<unsigned char>(b),
			static_cast<unsigned char>(c)};
	}
	return Color{};
}

static std::string colorText(const Color &color) {
	switch (color.kind) {
		case ColorKind::INDEXED:
			return "i" + std::to_string(color.index);
		case ColorKind::RGB:
			return "r" + std::to_string(color.red) + "," + std::to_string(color.green) + "," + std::to_string(color.blue);
		default:
			return "d";
	}
}

static std::string marksText(const std::u32string &marks) {
	std::string text;
	for (std::size_t i = 0; i < marks.size(); i++) {
		text += (i > 0 ? "+" : "") + std::to_string(static_cast<unsigned long>(marks[i]));
	}
	return text;
}

static int attrBits(const Style &style) {
	int bits = 0;
	int bit = 1;
	for (bool on : {style.bold, style.dim, style.italic, style.underline, style.inverse, style.hidden, style.strikethrough}) {
		if (on) {
			bits += bit;
		}
		bit *= 2;
	}
	return bits;
}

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
			long code = 0;
			int width = 1;
			words >> code >> width;
			grid->putChar(static_cast<char32_t>(code), width);
		} else if (op == "comb") {
			long code = 0;
			words >> code;
			grid->combineChar(static_cast<char32_t>(code));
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
		} else if (op == "pen") {
			Style style;
			style.foreground = readColor(words);
			style.background = readColor(words);
			int bits = 0;
			words >> bits;
			style.bold = bits & 1;
			style.dim = bits & 2;
			style.italic = bits & 4;
			style.underline = bits & 8;
			style.inverse = bits & 16;
			style.hidden = bits & 32;
			style.strikethrough = bits & 64;
			grid->setPen(style);
		} else if (op == "dch" || op == "ich" || op == "ech" || op == "il" || op == "dl" || op == "su" || op == "sd") {
			std::size_t count = 0;
			words >> count;
			if (op == "dch") {
				grid->deleteChars(count);
			} else if (op == "ich") {
				grid->insertChars(count);
			} else if (op == "ech") {
				grid->eraseChars(count);
			} else if (op == "il") {
				grid->insertRows(count);
			} else if (op == "dl") {
				grid->deleteRows(count);
			} else if (op == "su") {
				grid->scrollRegionUp(count);
			} else {
				grid->scrollRegionDown(count);
			}
		} else if (op == "region") {
			int top = 0;
			int bottom = 0;
			words >> top >> bottom;
			grid->setScrollRegion(top, bottom);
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
			Cell shown = cell ? *cell : Cell{};
			std::cout << (col > 0 ? " " : "") << static_cast<unsigned long>(shown.keycode) << "/"
				<< colorText(shown.style.foreground) << "/" << colorText(shown.style.background) << "/"
				<< attrBits(shown.style) << "/" << static_cast<int>(shown.width) << "/" << marksText(shown.combining);
		}
		std::cout << "\n";
	}
	return 0;
}
