#include "TabPage.h"

#include <algorithm>

#include <wx/dcclient.h>

#include "TerminalPane.h"
#include "values/Color.h"

TabPage::TabPage(wxWindow *parent, const std::string &workingDirectory)
: wxPanel(parent, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE), tree(0) {
	SetBackgroundStyle(wxBG_STYLE_PAINT);
	focusedId = addPane(workingDirectory);

	Bind(wxEVT_PAINT, &TabPage::OnPaint, this);
	Bind(wxEVT_SIZE, &TabPage::OnSize, this);
	Bind(wxEVT_MOUSE_CAPTURE_LOST, &TabPage::OnCaptureLost, this);
	for (auto type : {wxEVT_LEFT_DOWN, wxEVT_LEFT_UP, wxEVT_MOTION, wxEVT_LEAVE_WINDOW}) {
		Bind(type, &TabPage::OnMouse, this);
	}
	// focus landing on the tab itself (a click on a divider) goes to the pane
	Bind(wxEVT_SET_FOCUS, [this](wxFocusEvent &) { focusCurrentPane(); });
}

/*** Panes ************************************************************/

int TabPage::addPane(const std::string &workingDirectory) {
	int id = nextId++;
	auto *pane = new TerminalPane(this, workingDirectory);
	panes[id] = pane;

	pane->onInput = [this](TerminalPane *from, const std::string &bytes) { routeInput(from, bytes); };
	pane->onFocused = [this](TerminalPane *p) {
		int pid = idOf(p);
		if (pid >= 0 && pid != focusedId) {
			focusedId = pid;
			rememberFocus(pid);
			Refresh(false);
			if (onTitleChanged) onTitleChanged(this);
		}
	};
	pane->onClicked = [this](TerminalPane *p, bool toggle) {
		int pid = idOf(p);
		if (pid < 0) return;
		if (toggle) {
			if (!selected.erase(pid)) selected.insert(pid);
		} else {
			selected.clear();
		}
		focusPane(pid);
	};
	pane->onTitleChanged = [this](TerminalPane *p) {
		if (idOf(p) == focusedId && onTitleChanged) onTitleChanged(this);
	};
	pane->onExit = [this](TerminalPane *p) {
		int pid = idOf(p);
		if (pid >= 0) CallAfter([this, pid] { removePane(pid); });
	};
	return id;
}

int TabPage::idOf(const TerminalPane *pane) const {
	for (const auto &[id, p] : panes) {
		if (p == pane) return id;
	}
	return -1;
}

TerminalPane *TabPage::focusedPane() const {
	auto it = panes.find(focusedId);
	return it == panes.end() ? nullptr : it->second;
}

std::string TabPage::title() const {
	TerminalPane *pane = focusedPane();
	std::string text = pane ? pane->title() : std::string("shell");
	if (panes.size() > 1) text += " [" + std::to_string(panes.size()) + "]";
	if (syncActive()) text = "\u21C4 " + text;
	return text;
}

void TabPage::split(Orientation orientation) {
	TerminalPane *current = focusedPane();
	std::string directory = current ? current->currentDirectory() : std::string();
	int id = addPane(directory);
	tree.split(focusedId, orientation, id);
	placePanes();
	selected.clear();
	focusPane(id);
}

void TabPage::removePane(int id) {
	auto it = panes.find(id);
	if (it == panes.end()) return;
	if (panes.size() == 1) {
		if (onEmpty) onEmpty(this);
		return;
	}

	// focus moves to a neighbour of the closed pane
	if (id == focusedId) {
		// the most recently focused of the other panes
		focusHistory.erase(std::remove(focusHistory.begin(), focusHistory.end(), id), focusHistory.end());
		std::vector<int> others = tree.panes();
		others.erase(std::remove(others.begin(), others.end(), id), others.end());
		focusedId = focusHistory.empty() ? others.front() : focusHistory.back();
	}

	TerminalPane *pane = it->second;
	panes.erase(it);
	selected.erase(id);
	synced.erase(id);
	if (synced.size() < 2) synced.clear();
	tree.remove(id);
	focusHistory.erase(std::remove(focusHistory.begin(), focusHistory.end(), id), focusHistory.end());
	pane->Destroy();

	placePanes();
	focusPane(focusedId);
}

// removal waits for the event loop: the pane may be inside its own handler
// (its context menu) when this is called
void TabPage::closeFocusedPane() {
	int id = focusedId;
	CallAfter([this, id] { removePane(id); });
}

void TabPage::focusPane(int id) {
	auto it = panes.find(id);
	if (it == panes.end()) return;
	focusedId = id;
	rememberFocus(id);
	if (!it->second->HasFocus()) it->second->SetFocus();
	Refresh(false);
	if (onTitleChanged) onTitleChanged(this);
}

void TabPage::focusCurrentPane() {
	focusPane(focusedId);
}

/*** Navigation, selection and sync ***********************************/

void TabPage::rememberFocus(int id) {
	focusHistory.erase(std::remove(focusHistory.begin(), focusHistory.end(), id), focusHistory.end());
	focusHistory.push_back(id);
}

// of the adjacent panes, the one focused most recently, else the top/left one
std::optional<int> TabPage::neighbor(Direction direction) const {
	std::vector<int> candidates = tree.neighbors(focusedId, direction);
	if (candidates.empty()) return std::nullopt;
	for (auto it = focusHistory.rbegin(); it != focusHistory.rend(); ++it) {
		if (std::find(candidates.begin(), candidates.end(), *it) != candidates.end()) return *it;
	}
	return candidates.front();
}

bool TabPage::moveFocus(Direction direction) {
	std::optional<int> next = neighbor(direction);
	if (!next) return false;
	selected.clear();
	focusPane(*next);
	return true;
}

bool TabPage::extendSelection(Direction direction) {
	std::optional<int> next = neighbor(direction);
	if (!next) return false;
	selected.insert(focusedId);
	selected.insert(*next);
	focusPane(*next);
	return true;
}

/*
	With panes selected, Option+S adds them to the synchronized group, or
	takes them out if they are all in it already. With nothing selected it
	turns synchronization off, or, if it was off, synchronizes every pane.
*/
void TabPage::toggleSync() {
	if (selected.empty()) {
		if (syncActive()) {
			synced.clear();
		} else {
			for (const auto &entry : panes) synced.insert(entry.first);
		}
	} else {
		bool allSynced = std::all_of(selected.begin(), selected.end(),
			[this](int id) { return synced.count(id) > 0; });
		for (int id : selected) {
			if (allSynced) synced.erase(id);
			else synced.insert(id);
		}
	}
	if (synced.size() < 2) synced.clear();
	selected.clear();
	Refresh(false);
	if (onTitleChanged) onTitleChanged(this);
}

void TabPage::routeInput(TerminalPane *from, const std::string &bytes) {
	int id = idOf(from);
	if (synced.count(id)) {
		for (int target : synced) panes[target]->sendToShell(bytes);
	} else {
		from->sendToShell(bytes);
	}
}

/*** Layout and drawing ***********************************************/

void TabPage::placePanes() {
	wxSize size = GetClientSize();
	tree.layout({0, 0, size.GetWidth(), size.GetHeight()});
	for (const auto &[id, pane] : panes) {
		Rect r = tree.rectOf(id);
		pane->SetSize(r.x + PANE_BORDER, r.y + PANE_BORDER,
			std::max(1, r.width - 2 * PANE_BORDER), std::max(1, r.height - 2 * PANE_BORDER));
	}
	Refresh(false);
}

void TabPage::OnSize(wxSizeEvent &event) {
	placePanes();
	event.Skip();
}

void TabPage::OnPaint(wxPaintEvent &) {
	wxPaintDC dc(this);
	auto colour = [](const Rgb &c) { return wxColour(c.r, c.g, c.b); };

	dc.SetPen(*wxTRANSPARENT_PEN);
	dc.SetBrush(wxBrush(colour(PANE_DIVIDER_COLOR)));
	wxSize size = GetClientSize();
	dc.DrawRectangle(0, 0, size.GetWidth(), size.GetHeight());

	// each pane's frame says whether it is selected, synchronized or focused
	for (const auto &[id, pane] : panes) {
		Rgb frame = DEFAULT_BACKGROUND;
		if (selected.count(id)) frame = PANE_SELECTED_COLOR;
		else if (synced.count(id)) frame = PANE_SYNCED_COLOR;
		else if (id == focusedId && panes.size() > 1) frame = PANE_FOCUS_COLOR;
		Rect r = tree.rectOf(id);
		dc.SetBrush(wxBrush(colour(frame)));
		dc.DrawRectangle(r.x, r.y, r.width, r.height);
	}
}

/*** Divider dragging *************************************************/

std::optional<SplitTree::Divider> TabPage::dividerAt(int x, int y) const {
	for (const SplitTree::Divider &d : tree.dividers()) {
		// the frames on either side count as part of the divider
		Rect hit = d.rect;
		if (d.node->orientation == Orientation::HORIZONTAL) {
			hit.y -= PANE_BORDER;
			hit.height += 2 * PANE_BORDER;
		} else {
			hit.x -= PANE_BORDER;
			hit.width += 2 * PANE_BORDER;
		}
		if (hit.contains(x, y)) return d;
	}
	return std::nullopt;
}

void TabPage::OnMouse(wxMouseEvent &event) {
	wxEventType type = event.GetEventType();
	int x = event.GetX(), y = event.GetY();

	if (type == wxEVT_LEFT_DOWN) {
		if (auto divider = dividerAt(x, y)) {
			dragging = divider->node;
			CaptureMouse();
		}
	} else if (type == wxEVT_LEFT_UP) {
		if (HasCapture()) ReleaseMouse();
		dragging = nullptr;
		focusCurrentPane();
	} else if (type == wxEVT_MOTION) {
		if (dragging && event.LeftIsDown()) {
			tree.dragDivider(dragging, x, y);
			placePanes();
			return;
		}
		auto divider = dividerAt(x, y);
		if (!divider) {
			SetCursor(wxNullCursor);
		} else {
			SetCursor(wxCursor(divider->node->orientation == Orientation::HORIZONTAL
				? wxCURSOR_SIZENS : wxCURSOR_SIZEWE));
		}
	} else if (type == wxEVT_LEAVE_WINDOW && !dragging) {
		SetCursor(wxNullCursor);
	}
}

void TabPage::OnCaptureLost(wxMouseCaptureLostEvent &) {
	dragging = nullptr;
}
