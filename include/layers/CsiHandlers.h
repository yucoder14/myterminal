#ifndef MYTERMINAL_CSIHANDLERS_H
#define MYTERMINAL_CSIHANDLERS_H

#include <unordered_map>

#include "layers/Screen.h"
#include "parsers/ParsedAnsi.h"

using CsiHandler = void (Screen::*)(const ParsedAnsi &);

inline const std::unordered_map<char, CsiHandler> CSI_HANDLERS = {
	{'A', &Screen::cursorUp},
	{'B', &Screen::cursorDown},
	{'C', &Screen::cursorForward},
	{'D', &Screen::cursorBackward},
	{'G', &Screen::cursorToColumn},
	{'d', &Screen::cursorToRow},
	{'H', &Screen::cursorToPosition},
	{'f', &Screen::cursorToPosition},
	{'J', &Screen::eraseDisplay},
	{'K', &Screen::eraseLine},
	{'P', &Screen::deleteCharacters},
	{'@', &Screen::insertCharacters},
	{'X', &Screen::eraseCharacters},
	{'r', &Screen::setMargins},
	{'L', &Screen::insertLines},
	{'M', &Screen::deleteLines},
	{'S', &Screen::scrollContentUp},
	{'T', &Screen::scrollContentDown},
};

#endif
