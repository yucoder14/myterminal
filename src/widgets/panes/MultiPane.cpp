#include "widgets/panes/MultiPane.h"

#include <algorithm>
#include <memory>
#include <utility>
#include <vector>

#include "widgets/WindowDestroyer.h"
#include "widgets/terminal/core/values/Setting.h"

wxTerminal *MultiPane::activeTerminal() {
	return terminal(active_id);
}

void MultiPane::terminalRemoved(wxTerminal &removed) {
	int id = removed.GetId();
	std::optional<int> next;
	for (Direction direction : {Direction::LEFT, Direction::UP, Direction::RIGHT, Direction::DOWN}) {
		next = tree.neighbor(id, direction, area());
		if (next) {
			break;
		}
	}
	if (!tree.remove(id)) {
		return;
	}

	selected.erase(id);
	synced.erase(id);
	if (id == active_id) {
		active_id = next.value_or(tree.firstLeaf());
	}
	relayout();
	focusPane(active_id);
}

int MultiPane::addTerminal() {
	std::unique_ptr<wxTerminal, WindowDestroyer> created =
			std::make_unique<wxTerminal>(this, wxID_ANY, wxDefaultPosition, wxDefaultSize);
	int id = created->GetId();
	terminals.push_back(std::move(created));
	return id;
}

wxTerminal *MultiPane::terminal(int id) {
	auto found = std::find_if(terminals.begin(), terminals.end(),
			[id](const std::unique_ptr<wxTerminal, WindowDestroyer> &t) { return t->GetId() == id; });
	return found == terminals.end() ? nullptr : found->get();
}

Rect MultiPane::area() const {
	wxSize size = GetClientSize();
	return Rect{FRAME_PIXELS, FRAME_PIXELS,
			std::max(0, size.GetWidth() - 2 * FRAME_PIXELS), std::max(0, size.GetHeight() - 2 * FRAME_PIXELS)};
}

void MultiPane::relayout() {
	for (const auto &[id, rect] : tree.layout(area())) {
		wxTerminal *pane = terminal(id);
		if (pane != nullptr) {
			pane->SetSize(rect.x, rect.y, rect.width, rect.height);
		}
	}
	Refresh();
}

void MultiPane::split(Orientation orientation) {
	int id = addTerminal();
	tree.split(active_id, id, orientation);
	relayout();
	focusPane(id);
}

void MultiPane::focusPane(int id) {
	wxTerminal *pane = terminal(id);
	if (pane == nullptr) {
		return;
	}
	active_id = id;
	pane->SetFocus();
	Refresh();
}

void MultiPane::focusNeighbor(Direction direction) {
	std::optional<int> next = tree.neighbor(active_id, direction, area());
	if (next) {
		focusPane(*next);
	}
}

void MultiPane::resizeActive(Direction direction) {
	wxTerminal *pane = terminal(active_id);
	if (pane == nullptr) {
		return;
	}
	wxSize cell = pane->cellSize();
	bool horizontal = direction == Direction::LEFT || direction == Direction::RIGHT;
	if (tree.resize(active_id, direction, horizontal ? cell.GetWidth() : cell.GetHeight(), area())) {
		relayout();
	}
}

void MultiPane::extendSelection(Direction direction) {
	std::optional<int> next = tree.neighbor(active_id, direction, area());
	if (!next) {
		return;
	}
	if (selected.empty()) {
		selected.insert(active_id);
	}
	selected.insert(*next);
	focusPane(*next);
}

void MultiPane::toggleSelected(int id) {
	if (selected.empty()) {
		selected.insert(active_id);
	}
	if (selected.count(id) > 0) {
		selected.erase(id);
	} else {
		selected.insert(id);
	}
	Refresh();
}

void MultiPane::toggleSync() {
	if (!synced.empty()) {
		synced.clear();
		selected.clear();
	} else if (selected.size() >= 2) {
		synced = selected;
	} else {
		for (const auto &[id, rect] : tree.layout(area())) {
			synced.insert(id);
		}
	}
	Refresh();
}

void MultiPane::deliver(wxKeyEvent &event, int source) {
	if (synced.count(source) == 0) {
		event.Skip();
		return;
	}
	for (int id : synced) {
		wxTerminal *pane = terminal(id);
		if (pane != nullptr) {
			pane->type(event);
		}
	}
}

std::optional<Sash> MultiPane::sashAt(const wxPoint &position) const {
	for (const Sash &sash : tree.sashes(area())) {
		const Rect &r = sash.rect;
		if (position.x >= r.x && position.x < r.x + r.width && position.y >= r.y && position.y < r.y + r.height) {
			return sash;
		}
	}
	return std::nullopt;
}

bool MultiPane::arrowDirection(int key_code, Direction &direction) {
	switch (key_code) {
		case WXK_LEFT:
			direction = Direction::LEFT;
			return true;
		case WXK_RIGHT:
			direction = Direction::RIGHT;
			return true;
		case WXK_UP:
			direction = Direction::UP;
			return true;
		case WXK_DOWN:
			direction = Direction::DOWN;
			return true;
	}
	return false;
}

bool MultiPane::isSplitKey(const wxKeyEvent &event, int key, int unshifted_key) {
	int modifiers = event.GetModifiers();
	if (modifiers != wxMOD_ALT && modifiers != (wxMOD_ALT | wxMOD_SHIFT)) {
		return false;
	}
	if (event.GetUnicodeKey() == key || event.GetKeyCode() == key) {
		return true;
	}
	return modifiers == (wxMOD_ALT | wxMOD_SHIFT) && event.GetKeyCode() == unshifted_key;
}

void MultiPane::onSize(wxSizeEvent &event) {
	relayout();
	event.Skip();
}

void MultiPane::onPaint(wxPaintEvent &WXUNUSED(event)) {
	wxPaintDC dc(this);
	auto colour = [](const Rgb &rgb) { return wxColour(rgb.red, rgb.green, rgb.blue); };

	bool several = tree.leafCount() > 1;
	dc.SetPen(*wxTRANSPARENT_PEN);
	dc.SetBrush(wxBrush(colour(several ? DIVIDER_COLOUR : Setting{}.background)));
	dc.DrawRectangle(GetClientRect());
	if (!several) {
		return;
	}

	for (const auto &[id, rect] : tree.layout(area())) {
		Rgb frame;
		if (synced.count(id) > 0) {
			frame = SYNCED_COLOUR;
		} else if (selected.count(id) > 0) {
			frame = SELECTED_COLOUR;
		} else if (id == active_id) {
			frame = ACTIVE_COLOUR;
		} else {
			continue;
		}
		dc.SetBrush(wxBrush(colour(frame)));
		int left = rect.x - FRAME_PIXELS;
		int top = rect.y - FRAME_PIXELS;
		int width = rect.width + 2 * FRAME_PIXELS;
		int height = rect.height + 2 * FRAME_PIXELS;
		dc.DrawRectangle(left, top, width, FRAME_PIXELS);
		dc.DrawRectangle(left, rect.y + rect.height, width, FRAME_PIXELS);
		dc.DrawRectangle(left, top, FRAME_PIXELS, height);
		dc.DrawRectangle(rect.x + rect.width, top, FRAME_PIXELS, height);
	}
}

void MultiPane::onChildFocus(wxChildFocusEvent &event) {
	wxWindow *child = event.GetWindow();
	if (child != nullptr && child->GetId() != active_id && tree.contains(child->GetId())) {
		active_id = child->GetId();
		Refresh();
	}
	event.Skip();
}

void MultiPane::onCharHook(wxKeyEvent &event) {
	int modifiers = event.GetModifiers();
	Direction direction;
	if (arrowDirection(event.GetKeyCode(), direction)) {
		if (modifiers == wxMOD_ALT) {
			focusNeighbor(direction);
			return;
		}
		if (modifiers == (wxMOD_ALT | wxMOD_RAW_CONTROL)) {
			resizeActive(direction);
			return;
		}
		if (modifiers == wxMOD_SHIFT) {
			extendSelection(direction);
			return;
		}
	}
	if (modifiers == wxMOD_ALT && event.GetKeyCode() == SYNC_KEY) {
		toggleSync();
		return;
	}
	if (modifiers == wxMOD_ALT && event.GetKeyCode() == NORMALIZE_KEY) {
		tree.normalize(area(), selected.size() >= 2 ? selected : std::set<int>{});
		relayout();
		return;
	}
	if (isSplitKey(event, SPLIT_STACKED_KEY, SPLIT_STACKED_UNSHIFTED_KEY)) {
		split(Orientation::STACKED);
		return;
	}
	if (isSplitKey(event, SPLIT_SIDE_BY_SIDE_KEY, SPLIT_SIDE_BY_SIDE_UNSHIFTED_KEY)) {
		split(Orientation::SIDE_BY_SIDE);
		return;
	}
	event.Skip();
}

void MultiPane::onTerminalKey(wxKeyEvent &event) {
	wxWindow *source = dynamic_cast<wxWindow *>(event.GetEventObject());
	if (source == nullptr) {
		event.Skip();
		return;
	}
	deliver(event, source->GetId());
}

void MultiPane::onShiftClick(wxCommandEvent &event) {
	wxWindow *clicked = dynamic_cast<wxWindow *>(event.GetEventObject());
	if (clicked == nullptr || !tree.contains(clicked->GetId())) {
		event.Skip();
		return;
	}
	toggleSelected(clicked->GetId());
}

void MultiPane::onMouseDown(wxMouseEvent &event) {
	std::optional<Sash> sash = sashAt(event.GetPosition());
	if (sash) {
		dragging = sash;
		CaptureMouse();
		return;
	}
	event.Skip();
}

void MultiPane::onMouseUp(wxMouseEvent &event) {
	if (dragging) {
		dragging.reset();
		if (HasCapture()) {
			ReleaseMouse();
		}
		return;
	}
	event.Skip();
}

void MultiPane::onMouseMotion(wxMouseEvent &event) {
	wxPoint position = event.GetPosition();
	if (dragging) {
		int along = dragging->orientation == Orientation::STACKED ? position.y : position.x;
		tree.dragSash(dragging->node, along, area());
		relayout();
		return;
	}

	std::optional<Sash> sash = sashAt(position);
	if (sash) {
		SetCursor(wxCursor(sash->orientation == Orientation::STACKED ? wxCURSOR_SIZENS : wxCURSOR_SIZEWE));
		return;
	}
	SetCursor(wxNullCursor);
	event.Skip();
}

void MultiPane::onCaptureLost(wxMouseCaptureLostEvent &WXUNUSED(event)) {
	dragging.reset();
}
