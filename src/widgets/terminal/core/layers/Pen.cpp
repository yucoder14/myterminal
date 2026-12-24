#include "widgets/terminal/core/layers/Pen.h"

#include "widgets/terminal/core/values/Cell.h"
#include "widgets/terminal/core/values/Color.h"

const Style &Pen::style() const {
	return current;
}

void Pen::save(PenSlot slot) {
	(slot == PenSlot::MAIN ? saved_main : saved_alt) = current;
}

void Pen::restore(PenSlot slot) {
	current = slot == PenSlot::MAIN ? saved_main : saved_alt;
}

void Pen::selectGraphicRendition(const ParsedAnsi &csi) {
	const std::vector<int> &args = csi.args();
	if (args.empty()) {
		current = Style{};
	}

	for (std::size_t i = 0; i < args.size(); i++) {
		int code = args[i];
		if (code >= FOREGROUND_FIRST && code < FOREGROUND_FIRST + BASIC_COLOR_COUNT) {
			current.foreground = Color{ColorKind::INDEXED, static_cast<unsigned char>(code - FOREGROUND_FIRST)};
			continue;
		}
		if (code >= BACKGROUND_FIRST && code < BACKGROUND_FIRST + BASIC_COLOR_COUNT) {
			current.background = Color{ColorKind::INDEXED, static_cast<unsigned char>(code - BACKGROUND_FIRST)};
			continue;
		}
		if (code >= BRIGHT_FOREGROUND_FIRST && code < BRIGHT_FOREGROUND_FIRST + BASIC_COLOR_COUNT) {
			current.foreground = Color{ColorKind::INDEXED,
				static_cast<unsigned char>(code - BRIGHT_FOREGROUND_FIRST + BASIC_COLOR_COUNT)};
			continue;
		}
		if (code >= BRIGHT_BACKGROUND_FIRST && code < BRIGHT_BACKGROUND_FIRST + BASIC_COLOR_COUNT) {
			current.background = Color{ColorKind::INDEXED,
				static_cast<unsigned char>(code - BRIGHT_BACKGROUND_FIRST + BASIC_COLOR_COUNT)};
			continue;
		}

		switch (static_cast<SgrCode>(code)) {
			case SgrCode::RESET:
				current = Style{};
				break;
			case SgrCode::BOLD:
				current.bold = true;
				break;
			case SgrCode::DIM:
				current.dim = true;
				break;
			case SgrCode::ITALIC:
				current.italic = true;
				break;
			case SgrCode::UNDERLINE:
				current.underline = true;
				break;
			case SgrCode::INVERSE:
				current.inverse = true;
				break;
			case SgrCode::HIDDEN:
				current.hidden = true;
				break;
			case SgrCode::STRIKETHROUGH:
				current.strikethrough = true;
				break;
			case SgrCode::NORMAL_INTENSITY:
				current.bold = false;
				current.dim = false;
				break;
			case SgrCode::NOT_ITALIC:
				current.italic = false;
				break;
			case SgrCode::NOT_UNDERLINED:
				current.underline = false;
				break;
			case SgrCode::NOT_INVERSE:
				current.inverse = false;
				break;
			case SgrCode::NOT_HIDDEN:
				current.hidden = false;
				break;
			case SgrCode::NOT_STRIKETHROUGH:
				current.strikethrough = false;
				break;
			case SgrCode::FOREGROUND_EXTENDED:
				i = readExtendedColor(args, i + 1, current.foreground);
				break;
			case SgrCode::BACKGROUND_EXTENDED:
				i = readExtendedColor(args, i + 1, current.background);
				break;
			case SgrCode::FOREGROUND_DEFAULT:
				current.foreground = Color{};
				break;
			case SgrCode::BACKGROUND_DEFAULT:
				current.background = Color{};
				break;
			default:
				break;
		}
	}

}

std::size_t Pen::readExtendedColor(const std::vector<int> &args, std::size_t at, Color &color) const {
	if (at >= args.size()) {
		return at;
	}
	switch (static_cast<ColorFormat>(args[at])) {
		case ColorFormat::INDEXED:
			if (at + 1 < args.size()) {
				color = Color{ColorKind::INDEXED, static_cast<unsigned char>(args[at + 1])};
			}
			return at + 1;
		case ColorFormat::RGB:
			if (at + 3 < args.size()) {
				color = Color{ColorKind::RGB, 0, static_cast<unsigned char>(args[at + 1]),
					static_cast<unsigned char>(args[at + 2]), static_cast<unsigned char>(args[at + 3])};
			}
			return at + 3;
		default:
			return at;
	}
}
