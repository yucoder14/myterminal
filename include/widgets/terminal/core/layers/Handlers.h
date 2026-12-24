#ifndef MYTERMINAL_HANDLERS_H
#define MYTERMINAL_HANDLERS_H

#include <unordered_map>

#include "widgets/terminal/core/layers/Screen.h"
#include "widgets/terminal/core/parsers/ParsedAnsi.h"
#include "widgets/terminal/core/values/Tokens.h"

using TokenHandler = void (Screen::*)(const PtyData &);

inline const std::unordered_map<PtyDataType, TokenHandler> TOKEN_HANDLERS = {
	{PtyDataType::PRINTABLE, &Screen::onPrintable},
	{PtyDataType::BACKSPACE, &Screen::onBackspace},
	{PtyDataType::TAB, &Screen::onTab},
	{PtyDataType::CARRIAGE, &Screen::onCarriageReturn},
	{PtyDataType::NEWLINE, &Screen::onNewline},
	{PtyDataType::ESCAPE, &Screen::onEscape},
};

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
