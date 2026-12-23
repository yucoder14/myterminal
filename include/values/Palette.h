#ifndef MYTERMINAL_PALETTE_H
#define MYTERMINAL_PALETTE_H

#include <vector>

#include "values/Rgb.h"

inline const std::vector<Rgb> ANSI_PALETTE = {
	{0, 0, 0},
	{205, 0, 0},
	{0, 205, 0},
	{205, 205, 0},
	{0, 0, 238},
	{205, 0, 205},
	{0, 205, 205},
	{229, 229, 229},
	{127, 127, 127},
	{255, 0, 0},
	{0, 255, 0},
	{255, 255, 0},
	{92, 92, 255},
	{255, 0, 255},
	{0, 255, 255},
	{255, 255, 255},
};

#endif
