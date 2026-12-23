#ifndef MYTERMINAL_SETTING_H
#define MYTERMINAL_SETTING_H

#include <string>

struct Setting {
	struct Background {
		unsigned char red = 0;
		unsigned char green = 0;
		unsigned char blue = 0;
	};

	struct Fonts {
		int size = 15;
		std::string face_name;
	};

	Background background;
	Fonts fonts;
};

#endif
