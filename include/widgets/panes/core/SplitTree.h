#ifndef MYTERMINAL_SPLITTREE_H
#define MYTERMINAL_SPLITTREE_H

#include <cstddef>
#include <functional>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

#include "widgets/panes/core/Panes.h"

class SplitTree {
public:
	explicit SplitTree(int leaf)
	: root(std::make_unique<Node>()) {
		root->leaf = leaf;
	}

	void split(int leaf, int new_leaf, Orientation orientation);
	bool remove(int leaf);
	bool contains(int leaf) const;
	int firstLeaf() const;
	std::size_t leafCount() const;

	std::vector<std::pair<int, Rect>> layout(const Rect &area) const;
	std::vector<Sash> sashes(const Rect &area) const;
	void dragSash(std::size_t node, int position, const Rect &area);
	std::optional<int> neighbor(int leaf, Direction direction, const Rect &area) const;
	bool resize(int leaf, Direction direction, int pixels, const Rect &area);

private:
	struct Node {
		int leaf = 0;
		Orientation orientation = Orientation::STACKED;
		double ratio = HALF;
		std::unique_ptr<Node> first;
		std::unique_ptr<Node> second;
	};

	struct Step {
		Node *node = nullptr;
		Rect rect;
		bool in_first = false;
	};

	using Visitor = std::function<void(const Node &, const Rect &, std::size_t)>;

	static bool isLeaf(const Node &node);
	static int extent(const Node &node, const Rect &rect);
	static int firstExtent(const Node &node, const Rect &rect);
	static void splitRect(const Node &node, const Rect &rect, Rect &first, Rect &second, Rect &gap);
	static void setFirstExtent(Node &node, const Rect &rect, int first_extent);

	void visit(const Node &node, const Rect &rect, std::size_t &index, const Visitor &visitor) const;
	Node *find(Node &node, int leaf);
	Node *parentOf(Node &node, int leaf);
	Node *nodeAt(Node &node, std::size_t target, std::size_t &index, const Rect &rect, Rect &found);
	bool path(Node &node, const Rect &rect, int leaf, std::vector<Step> &steps);

	std::unique_ptr<Node> root;
};

#endif
