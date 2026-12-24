#ifndef MYTERMINAL_MENU_H
#define MYTERMINAL_MENU_H

#include <cstddef>

#include <wx/defs.h>

constexpr int ID_NEW_TAB = wxID_HIGHEST + 1;
constexpr int ID_NEW_WINDOW = wxID_HIGHEST + 2;
constexpr int ID_CLOSE_PANE = wxID_HIGHEST + 3;
constexpr int ID_NEXT_TAB = wxID_HIGHEST + 4;
constexpr int ID_PREV_TAB = wxID_HIGHEST + 5;
constexpr int ID_SPLIT_STACKED = wxID_HIGHEST + 6;
constexpr int ID_SPLIT_SIDE_BY_SIDE = wxID_HIGHEST + 7;
constexpr int ID_SELECT_TAB_FIRST = wxID_HIGHEST + 10;
constexpr std::size_t TAB_SHORTCUTS = 9;

#endif
