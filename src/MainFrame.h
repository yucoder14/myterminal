#pragma once

#include <optional>
#include <string>

#include <wx/aui/auibook.h>
#include <wx/frame.h>

#include "values/Geometry.h"

class TabPage;

/*
	MainFrame is a window with a row of tabs, each holding a TabPage. It
	owns the menus and the keyboard shortcuts that act on tabs and panes:
	Option+" / Option+: split, Option+arrows move between panes,
	Shift+arrows select panes, Option+S synchronizes them.
*/
class MainFrame : public wxFrame {
public:
	explicit MainFrame(const std::string &workingDirectory);

private:
	void buildMenus();
	void newTab(const std::string &workingDirectory);
	void closeTab(TabPage *tab);
	TabPage *currentTab() const;
	void updateTitles();

	void OnCharHook(wxKeyEvent &event);
	void OnMenu(wxCommandEvent &event);
	void OnPageChanged(wxAuiNotebookEvent &event);
	void OnPageClose(wxAuiNotebookEvent &event);

	std::optional<Direction> arrowDirection(int key) const;

	wxAuiNotebook *notebook;
};

inline constexpr int INITIAL_WIDTH = 900;
inline constexpr int INITIAL_HEIGHT = 600;
