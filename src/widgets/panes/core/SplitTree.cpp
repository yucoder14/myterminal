#include "widgets/panes/core/SplitTree.h"

#include <algorithm>
#include <cmath>
#include <limits>

void SplitTree::split(int leaf, int new_leaf, Orientation orientation) {
	Node *node = find(*root, leaf);
	if (node == nullptr) {
		return;
	}
	node->orientation = orientation;
	node->ratio = HALF;
	node->first = std::make_unique<Node>();
	node->first->leaf = leaf;
	node->second = std::make_unique<Node>();
	node->second->leaf = new_leaf;
}

bool SplitTree::remove(int leaf) {
	Node *parent = parentOf(*root, leaf);
	if (parent == nullptr) {
		return false;
	}
	bool first_removed = isLeaf(*parent->first) && parent->first->leaf == leaf;
	std::unique_ptr<Node> kept = std::move(first_removed ? parent->second : parent->first);
	*parent = std::move(*kept);
	return true;
}

bool SplitTree::contains(int leaf) const {
	bool found = false;
	std::size_t index = 0;
	visit(*root, Rect{}, index, [&found, leaf](const Node &node, const Rect &, std::size_t) {
		if (isLeaf(node) && node.leaf == leaf) {
			found = true;
		}
	});
	return found;
}

int SplitTree::firstLeaf() const {
	const Node *node = root.get();
	while (!isLeaf(*node)) {
		node = node->first.get();
	}
	return node->leaf;
}

std::size_t SplitTree::leafCount() const {
	std::size_t count = 0;
	std::size_t index = 0;
	visit(*root, Rect{}, index, [&count](const Node &node, const Rect &, std::size_t) {
		if (isLeaf(node)) {
			count++;
		}
	});
	return count;
}

std::vector<std::pair<int, Rect>> SplitTree::layout(const Rect &area) const {
	std::vector<std::pair<int, Rect>> leaves;
	std::size_t index = 0;
	visit(*root, area, index, [&leaves](const Node &node, const Rect &rect, std::size_t) {
		if (isLeaf(node)) {
			leaves.emplace_back(node.leaf, rect);
		}
	});
	return leaves;
}

std::vector<Sash> SplitTree::sashes(const Rect &area) const {
	std::vector<Sash> found;
	std::size_t index = 0;
	visit(*root, area, index, [&found](const Node &node, const Rect &rect, std::size_t node_index) {
		if (isLeaf(node)) {
			return;
		}
		Rect first, second, gap;
		splitRect(node, rect, first, second, gap);
		found.push_back(Sash{gap, node.orientation, node_index});
	});
	return found;
}

void SplitTree::dragSash(std::size_t node, int position, const Rect &area) {
	std::size_t index = 0;
	Rect rect;
	Node *split_node = nodeAt(*root, node, index, area, rect);
	if (split_node == nullptr || isLeaf(*split_node)) {
		return;
	}
	int origin = split_node->orientation == Orientation::STACKED ? rect.y : rect.x;
	setFirstExtent(*split_node, rect, position - origin - SASH_PIXELS / 2);
}

std::optional<int> SplitTree::neighbor(int leaf, Direction direction, const Rect &area) const {
	std::vector<std::pair<int, Rect>> leaves = layout(area);
	auto self = std::find_if(leaves.begin(), leaves.end(),
			[leaf](const std::pair<int, Rect> &entry) { return entry.first == leaf; });
	if (self == leaves.end()) {
		return std::nullopt;
	}
	const Rect &from = self->second;

	std::optional<int> best;
	int best_distance = std::numeric_limits<int>::max();
	int best_overlap = 0;
	for (const auto &[id, rect] : leaves) {
		if (id == leaf) {
			continue;
		}
		int distance = 0;
		int overlap = 0;
		switch (direction) {
			case Direction::LEFT:
				distance = from.x - (rect.x + rect.width);
				break;
			case Direction::RIGHT:
				distance = rect.x - (from.x + from.width);
				break;
			case Direction::UP:
				distance = from.y - (rect.y + rect.height);
				break;
			case Direction::DOWN:
				distance = rect.y - (from.y + from.height);
				break;
		}
		if (direction == Direction::LEFT || direction == Direction::RIGHT) {
			overlap = std::min(from.y + from.height, rect.y + rect.height) - std::max(from.y, rect.y);
		} else {
			overlap = std::min(from.x + from.width, rect.x + rect.width) - std::max(from.x, rect.x);
		}
		if (distance < 0 || overlap <= 0) {
			continue;
		}
		if (distance < best_distance || (distance == best_distance && overlap > best_overlap)) {
			best = id;
			best_distance = distance;
			best_overlap = overlap;
		}
	}
	return best;
}

bool SplitTree::resize(int leaf, Direction direction, int pixels, const Rect &area) {
	std::vector<Step> steps;
	if (!path(*root, area, leaf, steps)) {
		return false;
	}

	bool horizontal = direction == Direction::LEFT || direction == Direction::RIGHT;
	Orientation wanted = horizontal ? Orientation::SIDE_BY_SIDE : Orientation::STACKED;
	bool forward = direction == Direction::RIGHT || direction == Direction::DOWN;
	int delta = forward ? pixels : -pixels;

	auto matching = [&steps, wanted](bool in_first) {
		return std::find_if(steps.rbegin(), steps.rend(), [wanted, in_first](const Step &step) {
			return step.node->orientation == wanted && step.in_first == in_first;
		});
	};
	auto step = matching(forward);
	if (step == steps.rend()) {
		step = matching(!forward);
	}
	if (step == steps.rend()) {
		return false;
	}

	double before = step->node->ratio;
	setFirstExtent(*step->node, step->rect, firstExtent(*step->node, step->rect) + delta);
	return step->node->ratio != before;
}

void SplitTree::normalize(const Rect &area, const std::set<int> &selected) {
	normalizeNode(*root, area, selected);
}

bool SplitTree::isLeaf(const Node &node) {
	return !node.first;
}

int SplitTree::extent(const Node &node, const Rect &rect) {
	return node.orientation == Orientation::STACKED ? rect.height : rect.width;
}

int SplitTree::firstExtent(const Node &node, const Rect &rect) {
	int available = std::max(0, extent(node, rect) - SASH_PIXELS);
	int lowest = std::min(MIN_PANE_PIXELS, available / 2);
	int first = static_cast<int>(std::lround(available * node.ratio));
	return std::clamp(first, lowest, available - lowest);
}

void SplitTree::splitRect(const Node &node, const Rect &rect, Rect &first, Rect &second, Rect &gap) {
	int available = std::max(0, extent(node, rect) - SASH_PIXELS);
	int first_extent = firstExtent(node, rect);
	int second_extent = available - first_extent;
	if (node.orientation == Orientation::STACKED) {
		first = Rect{rect.x, rect.y, rect.width, first_extent};
		gap = Rect{rect.x, rect.y + first_extent, rect.width, SASH_PIXELS};
		second = Rect{rect.x, rect.y + first_extent + SASH_PIXELS, rect.width, second_extent};
	} else {
		first = Rect{rect.x, rect.y, first_extent, rect.height};
		gap = Rect{rect.x + first_extent, rect.y, SASH_PIXELS, rect.height};
		second = Rect{rect.x + first_extent + SASH_PIXELS, rect.y, second_extent, rect.height};
	}
}

void SplitTree::setFirstExtent(Node &node, const Rect &rect, int first_extent) {
	int available = extent(node, rect) - SASH_PIXELS;
	if (available <= 0) {
		return;
	}
	int lowest = std::min(MIN_PANE_PIXELS, available / 2);
	first_extent = std::clamp(first_extent, lowest, available - lowest);
	node.ratio = static_cast<double>(first_extent) / available;
}

std::size_t SplitTree::weight(const Node &node, Orientation orientation) {
	if (isLeaf(node) || node.orientation != orientation) {
		return 1;
	}
	return weight(*node.first, orientation) + weight(*node.second, orientation);
}

bool SplitTree::containsAny(const Node &node, const std::set<int> &leaves) {
	if (isLeaf(node)) {
		return leaves.count(node.leaf) > 0;
	}
	return containsAny(*node.first, leaves) || containsAny(*node.second, leaves);
}

void SplitTree::segments(Node &node, const Rect &rect, Orientation orientation, std::vector<Segment> &found) {
	if (isLeaf(node) || node.orientation != orientation) {
		found.push_back(Segment{&node, rect});
		return;
	}
	Rect first, second, gap;
	splitRect(node, rect, first, second, gap);
	segments(*node.first, first, orientation, found);
	segments(*node.second, second, orientation, found);
}

void SplitTree::applyExtents(Node &node, const Rect &rect, Orientation orientation, const std::vector<int> &extents, std::size_t &index) {
	if (isLeaf(node) || node.orientation != orientation) {
		index++;
		return;
	}
	std::size_t count = weight(*node.first, orientation);
	int first_extent = SASH_PIXELS * static_cast<int>(count - 1);
	for (std::size_t i = index; i < index + count; i++) {
		first_extent += extents[i];
	}
	setFirstExtent(node, rect, first_extent);

	Rect first, second, gap;
	splitRect(node, rect, first, second, gap);
	applyExtents(*node.first, first, orientation, extents, index);
	applyExtents(*node.second, second, orientation, extents, index);
}

void SplitTree::normalizeNode(Node &node, const Rect &rect, const std::set<int> &selected) {
	if (isLeaf(node)) {
		return;
	}
	Orientation orientation = node.orientation;
	std::vector<Segment> chain;
	segments(node, rect, orientation, chain);

	std::vector<int> extents;
	std::vector<std::size_t> chosen;
	int total = 0;
	for (std::size_t i = 0; i < chain.size(); i++) {
		extents.push_back(extent(node, chain[i].rect));
		if (selected.empty() || containsAny(*chain[i].node, selected)) {
			chosen.push_back(i);
			total += extents[i];
		}
	}

	if (chosen.size() >= 2) {
		int share = total / static_cast<int>(chosen.size());
		int remainder = total % static_cast<int>(chosen.size());
		for (std::size_t k = 0; k < chosen.size(); k++) {
			extents[chosen[k]] = share + (static_cast<int>(k) < remainder ? 1 : 0);
		}
		std::size_t index = 0;
		applyExtents(node, rect, orientation, extents, index);
		chain.clear();
		segments(node, rect, orientation, chain);
	}

	for (const Segment &segment : chain) {
		normalizeNode(*segment.node, segment.rect, selected);
	}
}

void SplitTree::visit(const Node &node, const Rect &rect, std::size_t &index, const Visitor &visitor) const {
	visitor(node, rect, index);
	index++;
	if (isLeaf(node)) {
		return;
	}
	Rect first, second, gap;
	splitRect(node, rect, first, second, gap);
	visit(*node.first, first, index, visitor);
	visit(*node.second, second, index, visitor);
}

SplitTree::Node *SplitTree::find(Node &node, int leaf) {
	if (isLeaf(node)) {
		return node.leaf == leaf ? &node : nullptr;
	}
	Node *found = find(*node.first, leaf);
	return found != nullptr ? found : find(*node.second, leaf);
}

SplitTree::Node *SplitTree::parentOf(Node &node, int leaf) {
	if (isLeaf(node)) {
		return nullptr;
	}
	if ((isLeaf(*node.first) && node.first->leaf == leaf) || (isLeaf(*node.second) && node.second->leaf == leaf)) {
		return &node;
	}
	Node *found = parentOf(*node.first, leaf);
	return found != nullptr ? found : parentOf(*node.second, leaf);
}

SplitTree::Node *SplitTree::nodeAt(Node &node, std::size_t target, std::size_t &index, const Rect &rect, Rect &found) {
	if (index == target) {
		found = rect;
		return &node;
	}
	index++;
	if (isLeaf(node)) {
		return nullptr;
	}
	Rect first, second, gap;
	splitRect(node, rect, first, second, gap);
	Node *result = nodeAt(*node.first, target, index, first, found);
	return result != nullptr ? result : nodeAt(*node.second, target, index, second, found);
}

bool SplitTree::path(Node &node, const Rect &rect, int leaf, std::vector<Step> &steps) {
	if (isLeaf(node)) {
		return node.leaf == leaf;
	}
	Rect first, second, gap;
	splitRect(node, rect, first, second, gap);
	steps.push_back(Step{&node, rect, true});
	if (path(*node.first, first, leaf, steps)) {
		return true;
	}
	steps.back().in_first = false;
	if (path(*node.second, second, leaf, steps)) {
		return true;
	}
	steps.pop_back();
	return false;
}
