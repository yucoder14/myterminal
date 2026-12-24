# `include/widgets/panes/core/SplitTree.h` / `src/widgets/panes/core/SplitTree.cpp`

[Back to the index](../../../../MAP.md)

wx-free binary tree of splits. Leaves are terminal ids (`wxWindow::GetId()`); splits hold an orientation and a ratio. Computes the panes' rects, the dividers, directional neighbours, keyboard/drag resizing and normalizing.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `SplitTree` | class | `include/widgets/panes/core/SplitTree.h:14` | — |
| `SplitTree::SplitTree` | constructor | `include/widgets/panes/core/SplitTree.h:16` | inline |
| `SplitTree::split` | method | `include/widgets/panes/core/SplitTree.h:21` | `src/widgets/panes/core/SplitTree.cpp:7` |
| `SplitTree::remove` | method | `include/widgets/panes/core/SplitTree.h:22` | `src/widgets/panes/core/SplitTree.cpp:20` |
| `SplitTree::contains` | method | `include/widgets/panes/core/SplitTree.h:23` | `src/widgets/panes/core/SplitTree.cpp:31` |
| `SplitTree::firstLeaf` | method | `include/widgets/panes/core/SplitTree.h:24` | `src/widgets/panes/core/SplitTree.cpp:42` |
| `SplitTree::leafCount` | method | `include/widgets/panes/core/SplitTree.h:25` | `src/widgets/panes/core/SplitTree.cpp:50` |
| `SplitTree::layout` | method | `include/widgets/panes/core/SplitTree.h:27` | `src/widgets/panes/core/SplitTree.cpp:61` |
| `SplitTree::sashes` | method | `include/widgets/panes/core/SplitTree.h:28` | `src/widgets/panes/core/SplitTree.cpp:72` |
| `SplitTree::dragSash` | method | `include/widgets/panes/core/SplitTree.h:29` | `src/widgets/panes/core/SplitTree.cpp:86` |
| `SplitTree::neighbor` | method | `include/widgets/panes/core/SplitTree.h:30` | `src/widgets/panes/core/SplitTree.cpp:97` |
| `SplitTree::resize` | method | `include/widgets/panes/core/SplitTree.h:31` | `src/widgets/panes/core/SplitTree.cpp:146` |
| `SplitTree::normalize` | method | `include/widgets/panes/core/SplitTree.h:32` | `src/widgets/panes/core/SplitTree.cpp:175` |
| `SplitTree::isLeaf` | static method (private) | `include/widgets/panes/core/SplitTree.h:56` | `src/widgets/panes/core/SplitTree.cpp:179` |
| `SplitTree::extent` | static method (private) | `include/widgets/panes/core/SplitTree.h:57` | `src/widgets/panes/core/SplitTree.cpp:183` |
| `SplitTree::firstExtent` | static method (private) | `include/widgets/panes/core/SplitTree.h:58` | `src/widgets/panes/core/SplitTree.cpp:187` |
| `SplitTree::splitRect` | static method (private) | `include/widgets/panes/core/SplitTree.h:59` | `src/widgets/panes/core/SplitTree.cpp:194` |
| `SplitTree::setFirstExtent` | static method (private) | `include/widgets/panes/core/SplitTree.h:60` | `src/widgets/panes/core/SplitTree.cpp:209` |
| `SplitTree::weight` | static method (private) | `include/widgets/panes/core/SplitTree.h:61` | `src/widgets/panes/core/SplitTree.cpp:219` |
| `SplitTree::containsAny` | static method (private) | `include/widgets/panes/core/SplitTree.h:62` | `src/widgets/panes/core/SplitTree.cpp:226` |
| `SplitTree::segments` | static method (private) | `include/widgets/panes/core/SplitTree.h:63` | `src/widgets/panes/core/SplitTree.cpp:233` |
| `SplitTree::applyExtents` | static method (private) | `include/widgets/panes/core/SplitTree.h:64` | `src/widgets/panes/core/SplitTree.cpp:244` |
| `SplitTree::normalizeNode` | static method (private) | `include/widgets/panes/core/SplitTree.h:65` | `src/widgets/panes/core/SplitTree.cpp:262` |
| `SplitTree::visit` | method (private) | `include/widgets/panes/core/SplitTree.h:67` | `src/widgets/panes/core/SplitTree.cpp:298` |
| `SplitTree::find` | method (private) | `include/widgets/panes/core/SplitTree.h:68` | `src/widgets/panes/core/SplitTree.cpp:310` |
| `SplitTree::parentOf` | method (private) | `include/widgets/panes/core/SplitTree.h:69` | `src/widgets/panes/core/SplitTree.cpp:318` |
| `SplitTree::nodeAt` | method (private) | `include/widgets/panes/core/SplitTree.h:70` | `src/widgets/panes/core/SplitTree.cpp:329` |
| `SplitTree::path` | method (private) | `include/widgets/panes/core/SplitTree.h:71` | `src/widgets/panes/core/SplitTree.cpp:344` |
| `SplitTree::Node` | struct (private: `leaf`, `orientation`, `ratio`, `first`, `second`) | `include/widgets/panes/core/SplitTree.h:33` | — |
| `SplitTree::Step` | struct (private: `node`, `rect`, `in_first`) | `include/widgets/panes/core/SplitTree.h:41` | — |
| `SplitTree::Segment` | struct (private: `node`, `rect`) | `include/widgets/panes/core/SplitTree.h:49` | — |
| `SplitTree::Visitor` | type alias (private) | `include/widgets/panes/core/SplitTree.h:54` | — |
| `SplitTree::root` | member | `include/widgets/panes/core/SplitTree.h:17` | — |
