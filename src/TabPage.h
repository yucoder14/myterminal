#pragma once

#include <functional>
#include <map>
#include <set>
#include <optional>
#include <string>
#include <vector>

#include <wx/panel.h>

#include "SplitTree.h"

class TerminalPane;

/*
	TabPage is the content of one tab: one or more TerminalPanes laid out by
	a SplitTree. It tracks which pane has focus, which panes are selected
	(Shift+arrows, Command-click) and which are synchronized (Option+S):
	text typed into a synchronized pane is sent to all of them.

	It draws the dividers and the frame of each pane, and lets the mouse drag
	the dividers.
*/
class TabPage : public wxPanel {
public:
	TabPage(wxWindow *parent, const std::string &workingDirectory);

	std::function<void(TabPage *)> onEmpty;
	std::function<void(TabPage *)> onTitleChanged;

	void split(Orientation orientation);
	bool moveFocus(Direction direction);
	bool extendSelection(Direction direction);
	void toggleSync();
	void closeFocusedPane();
	void focusCurrentPane();

	TerminalPane *focusedPane() const;
	std::string title() const;
	bool syncActive() const { return !synced.empty(); }

private:
	int addPane(const std::string &workingDirectory);
	void removePane(int id);
	void focusPane(int id);
	std::optional<int> neighbor(Direction direction) const;
	void rememberFocus(int id);
	void routeInput(TerminalPane *from, const std::string &bytes);
	int idOf(const TerminalPane *pane) const;
	void placePanes();
	std::optional<SplitTree::Divider> dividerAt(int x, int y) const;

	void OnPaint(wxPaintEvent &event);
	void OnSize(wxSizeEvent &event);
	void OnMouse(wxMouseEvent &event);
	void OnCaptureLost(wxMouseCaptureLostEvent &event);

	std::map<int, TerminalPane *> panes;
	SplitTree tree;
	int focusedId = 0;
	int nextId = 0;
	std::set<int> selected;
	std::set<int> synced;
	// pane ids, most recently focused last
	std::vector<int> focusHistory;
	SplitTree::Node *dragging = nullptr;
};
