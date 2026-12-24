#ifndef MYTERMINAL_PEN_H
#define MYTERMINAL_PEN_H

#include <cstddef>
#include <vector>

#include "widgets/terminal/core/parsers/ParsedAnsi.h"
#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Color.h"

enum class PenSlot {
	MAIN,
	ALT
};

class Pen {
public:
	const Style &style() const;
	void selectGraphicRendition(const ParsedAnsi &csi);
	void save(PenSlot slot);
	void restore(PenSlot slot);

private:
	std::size_t readExtendedColor(const std::vector<int> &args, std::size_t at, Color &color) const;

	Style current;
	Style saved_main;
	Style saved_alt;
};

#endif
