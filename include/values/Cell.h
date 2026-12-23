#ifndef MYTERMINAL_CELL_H
#define MYTERMINAL_CELL_H

#include "values/Style.h"

struct Cell {
	char keycode = 0;
	Style style;
};

#endif
