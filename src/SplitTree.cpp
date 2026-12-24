#include "SplitTree.h"

#include <algorithm>
#include <cstdlib>
#include <functional>

SplitTree::SplitTree(int firstPaneId) : root(std::make_unique<Node>()) {
	root->paneId = firstPaneId;
}

SplitTree::Node *SplitTree::find(int paneId) const {
	std::function<Node *(Node *)> search = [&](Node *node) -> Node * {
		if (!node) return nullptr;
		if (node->leaf()) return node->paneId == paneId ? node : nullptr;
		if (Node *found = search(node->first.get())) return found;
		return search(node->second.get());
	};
	return search(root.get());
}

bool SplitTree::contains(int paneId) const {
	return find(paneId) != nullptr;
}

void SplitTree::split(int paneId, Orientation orientation, int newPaneId) {
	Node *node = find(paneId);
	if (!node) return;

	// the leaf becomes a split whose children are the old and the new pane
	auto first = std::make_unique<Node>();
	first->paneId = paneId;
	first->parent = node;
	auto second = std::make_unique<Node>();
	second->paneId = newPaneId;
	second->parent = node;

	node->paneId = -1;
	node->orientation = orientation;
	node->ratio = 0.5;
	node->first = std::move(first);
	node->second = std::move(second);
	layoutNode(node, node->rect);
}

bool SplitTree::remove(int paneId) {
	Node *node = find(paneId);
	if (!node || !node->parent) return false;

	Node *parent = node->parent;
	std::unique_ptr<Node> sibling =
		parent->first.get() == node ? std::move(parent->second) : std::move(parent->first);

	// the sibling replaces the parent in the tree
	Node *grand = parent->parent;
	sibling->parent = grand;
	if (!grand) {
		root = std::move(sibling);
	} else if (grand->first.get() == parent) {
		grand->first = std::move(sibling);
	} else {
		grand->second = std::move(sibling);
	}
	layout(area);
	return true;
}

void SplitTree::layout(const Rect &newArea) {
	area = newArea;
	layoutNode(root.get(), area);
}

void SplitTree::layoutNode(Node *node, const Rect &rect) {
	node->rect = rect;
	if (node->leaf()) return;

	Rect a = rect, b = rect;
	if (node->orientation == Orientation::HORIZONTAL) {
		int usable = std::max(0, rect.height - DIVIDER_SIZE);
		a.height = static_cast<int>(usable * node->ratio + 0.5);
		b.y = rect.y + a.height + DIVIDER_SIZE;
		b.height = usable - a.height;
	} else {
		int usable = std::max(0, rect.width - DIVIDER_SIZE);
		a.width = static_cast<int>(usable * node->ratio + 0.5);
		b.x = rect.x + a.width + DIVIDER_SIZE;
		b.width = usable - a.width;
	}
	layoutNode(node->first.get(), a);
	layoutNode(node->second.get(), b);
}

std::vector<int> SplitTree::panes() const {
	std::vector<int> ids;
	std::function<void(const Node *)> walk = [&](const Node *node) {
		if (node->leaf()) {
			ids.push_back(node->paneId);
			return;
		}
		walk(node->first.get());
		walk(node->second.get());
	};
	walk(root.get());
	return ids;
}

Rect SplitTree::rectOf(int paneId) const {
	Node *node = find(paneId);
	return node ? node->rect : Rect();
}

std::optional<int> SplitTree::paneAt(int x, int y) const {
	for (int id : panes()) {
		if (rectOf(id).contains(x, y)) return id;
	}
	return std::nullopt;
}

/*
	The neighbours in a direction are the panes on that side whose edge is
	closest, among those that overlap the current pane across the direction
	of travel. They are returned top to bottom or left to right.
*/
std::vector<int> SplitTree::neighbors(int paneId, Direction direction) const {
	Node *node = find(paneId);
	if (!node) return {};
	const Rect from = node->rect;
	bool horizontal = direction == Direction::LEFT || direction == Direction::RIGHT;

	struct Candidate {
		int id, distance, position;
	};
	std::vector<Candidate> candidates;
	for (int id : panes()) {
		if (id == paneId) continue;
		const Rect to = rectOf(id);
		int distance = 0;
		switch (direction) {
			case Direction::LEFT: distance = from.x - to.right(); break;
			case Direction::RIGHT: distance = to.x - from.right(); break;
			case Direction::UP: distance = from.y - to.bottom(); break;
			case Direction::DOWN: distance = to.y - from.bottom(); break;
		}
		int overlap = horizontal
			? std::min(from.bottom(), to.bottom()) - std::max(from.y, to.y)
			: std::min(from.right(), to.right()) - std::max(from.x, to.x);
		if (distance < 0 || overlap <= 0) continue;
		candidates.push_back({id, distance, horizontal ? to.y : to.x});
	}
	if (candidates.empty()) return {};

	int nearest = std::min_element(candidates.begin(), candidates.end(),
		[](const Candidate &a, const Candidate &b) { return a.distance < b.distance; })->distance;
	candidates.erase(std::remove_if(candidates.begin(), candidates.end(),
		[nearest](const Candidate &c) { return c.distance != nearest; }), candidates.end());
	std::sort(candidates.begin(), candidates.end(),
		[](const Candidate &a, const Candidate &b) { return a.position < b.position; });

	std::vector<int> ids;
	for (const Candidate &c : candidates) ids.push_back(c.id);
	return ids;
}

std::vector<SplitTree::Divider> SplitTree::dividers() const {
	std::vector<Divider> out;
	std::function<void(Node *)> walk = [&](Node *node) {
		if (node->leaf()) return;
		Rect r = node->rect;
		const Rect &a = node->first->rect;
		if (node->orientation == Orientation::HORIZONTAL) {
			r.y = a.bottom();
			r.height = DIVIDER_SIZE;
		} else {
			r.x = a.right();
			r.width = DIVIDER_SIZE;
		}
		out.push_back({r, node});
		walk(node->first.get());
		walk(node->second.get());
	};
	walk(root.get());
	return out;
}

void SplitTree::dragDivider(Node *node, int x, int y) {
	if (!node || node->leaf()) return;
	const Rect &r = node->rect;
	double ratio = node->orientation == Orientation::HORIZONTAL
		? (y - r.y - DIVIDER_SIZE / 2.0) / std::max(1, r.height - DIVIDER_SIZE)
		: (x - r.x - DIVIDER_SIZE / 2.0) / std::max(1, r.width - DIVIDER_SIZE);
	node->ratio = std::clamp(ratio, MIN_SPLIT_RATIO, 1.0 - MIN_SPLIT_RATIO);
	layoutNode(node, node->rect);
}
