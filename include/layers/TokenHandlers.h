#ifndef MYTERMINAL_TOKENHANDLERS_H
#define MYTERMINAL_TOKENHANDLERS_H

#include <unordered_map>

#include "layers/Screen.h"
#include "values/PtyData.h"

using TokenHandler = void (Screen::*)(const PtyData &);

inline const std::unordered_map<PtyDataType, TokenHandler> TOKEN_HANDLERS = {
	{PtyDataType::PRINTABLE, &Screen::onPrintable},
	{PtyDataType::BACKSPACE, &Screen::onBackspace},
	{PtyDataType::TAB, &Screen::onTab},
	{PtyDataType::CARRIAGE, &Screen::onCarriageReturn},
	{PtyDataType::NEWLINE, &Screen::onNewline},
	{PtyDataType::ESCAPE, &Screen::onEscape},
};

#endif
