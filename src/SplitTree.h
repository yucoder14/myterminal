#pragma once

#include <memory>
#include <optional>
#include <vector>

#include "values/Geometry.h"

/*
	SplitTree is the layout of the panes in one tab: a binary tree whose
	leaves are pane ids and whose inner nodes split their rectangle in two.
	It knows nothing about windows; TabPage maps the ids to TerminalPanes
	and places them at the rectangles computed here.
*/
class SplitTree {
public:
	struct Node {
		int paneId = -1; // leaf when >= 0
		Orientation orientation = Orientation::VERTICAL;
		double ratio = 0.5; // share of the first child
		std::unique_ptr<Node> first, second;
		Node *parent = nullptr;
		Rect rect;

		bool leaf() const { return paneId >= 0; }
	};

	// the gap between the two children of a split, which can be dragged
	struct Divider {
		Rect rect;
		Node *node;
	};

	explicit SplitTree(int firstPaneId);

	// splits the pane in two; the new pane takes the second (bottom/right) half
	void split(int paneId, Orientation orientation, int newPaneId);
	// removes a pane; its sibling takes its space. The last pane cannot be removed.
	bool remove(int paneId);
	bool contains(int paneId) const;
	int size() const { return static_cast<int>(panes().size()); }

	void layout(const Rect &area);
	std::vector<int> panes() const; // in reading order
	Rect rectOf(int paneId) const;
	std::optional<int> paneAt(int x, int y) const;
	// adjacent panes in a direction, top to bottom or left to right
	std::vector<int> neighbors(int paneId, Direction direction) const;

	std::vector<Divider> dividers() const;
	// moves a divider so that it sits at the given window position
	void dragDivider(Node *node, int x, int y);

private:
	Node *find(int paneId) const;
	void layoutNode(Node *node, const Rect &area);

	std::unique_ptr<Node> root;
	Rect area;
};
