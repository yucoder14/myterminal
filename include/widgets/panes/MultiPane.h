#ifndef MYTERMINAL_MULTIPANE_H
#define MYTERMINAL_MULTIPANE_H

#include <cstddef>
#include <optional>
#include <set>

#include <wx/wx.h>

#include "widgets/Events.h"
#include "widgets/panes/Pane.h"
#include "widgets/panes/core/Panes.h"
#include "widgets/panes/core/SplitTree.h"
#include "widgets/terminal/wxTerminal.h"

class MultiPane : public Pane {
public:
	explicit MultiPane(wxWindow *parent)
	: Pane(parent), tree(addTerminal()), active_id(tree.firstLeaf()) {
		SetBackgroundStyle(wxBG_STYLE_PAINT);
		Bind(wxEVT_SIZE, &MultiPane::onSize, this);
		Bind(wxEVT_PAINT, &MultiPane::onPaint, this);
		Bind(wxEVT_CHILD_FOCUS, &MultiPane::onChildFocus, this);
		Bind(wxEVT_CHAR_HOOK, &MultiPane::onCharHook, this);
		Bind(EVT_TERMINAL_KEY, &MultiPane::onTerminalKey, this);
		Bind(EVT_TERMINAL_SHIFT_CLICK, &MultiPane::onShiftClick, this);
		Bind(wxEVT_LEFT_DOWN, &MultiPane::onMouseDown, this);
		Bind(wxEVT_LEFT_UP, &MultiPane::onMouseUp, this);
		Bind(wxEVT_MOTION, &MultiPane::onMouseMotion, this);
		Bind(wxEVT_MOUSE_CAPTURE_LOST, &MultiPane::onCaptureLost, this);
	}

	wxTerminal *activeTerminal() override;
	void split(Orientation orientation) override;

protected:
	void terminalRemoved(wxTerminal &terminal) override;

private:
	int addTerminal();
	wxTerminal *terminal(int id);
	Rect area() const;
	void relayout();
	void focusPane(int id);
	void focusNeighbor(Direction direction);
	void resizeActive(Direction direction);
	void extendSelection(Direction direction);
	void toggleSelected(int id);
	void toggleSync();
	void deliver(wxKeyEvent &event, int source);
	std::optional<Sash> sashAt(const wxPoint &position) const;
	static bool arrowDirection(int key_code, Direction &direction);
	static bool isSplitKey(const wxKeyEvent &event, int key, int unshifted_key);

	void onSize(wxSizeEvent &event);
	void onPaint(wxPaintEvent &event);
	void onChildFocus(wxChildFocusEvent &event);
	void onCharHook(wxKeyEvent &event);
	void onTerminalKey(wxKeyEvent &event);
	void onShiftClick(wxCommandEvent &event);
	void onMouseDown(wxMouseEvent &event);
	void onMouseUp(wxMouseEvent &event);
	void onMouseMotion(wxMouseEvent &event);
	void onCaptureLost(wxMouseCaptureLostEvent &event);

	SplitTree tree;
	int active_id;
	std::set<int> selected;
	std::set<int> synced;
	std::optional<Sash> dragging;
};

#endif
