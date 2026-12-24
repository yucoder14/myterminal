#ifndef MYTERMINAL_SETTING_H
#define MYTERMINAL_SETTING_H

#include <string>
#include <string_view>

#include "widgets/terminal/core/values/Color.h"

struct Setting {
	struct Fonts {
		int size = 15;
		std::string face_name;
	};

	Rgb background{0, 0, 0};
	Rgb foreground{255, 255, 255};
	Fonts fonts;
};

constexpr std::string_view TERM_TYPE = "xterm-256color";

#endif
