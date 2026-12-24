# `include/widgets/panes/core/SplitTree.h` / `src/widgets/panes/core/SplitTree.cpp`

[Back to the index](../../../../MAP.md)

wx-free binary tree of splits. Leaves are terminal ids (`wxWindow::GetId()`); splits hold an orientation and a ratio. Computes the panes' rects, the dividers, directional neighbours and keyboard/drag resizing.

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `SplitTree` | class | `include/widgets/panes/core/SplitTree.h:13` | — |
| `SplitTree::SplitTree` | constructor | `include/widgets/panes/core/SplitTree.h:15` | inline |
| `SplitTree::split` | method | `include/widgets/panes/core/SplitTree.h:20` | `src/widgets/panes/core/SplitTree.cpp:7` |
| `SplitTree::remove` | method | `include/widgets/panes/core/SplitTree.h:21` | `src/widgets/panes/core/SplitTree.cpp:20` |
| `SplitTree::contains` | method | `include/widgets/panes/core/SplitTree.h:22` | `src/widgets/panes/core/SplitTree.cpp:31` |
| `SplitTree::firstLeaf` | method | `include/widgets/panes/core/SplitTree.h:23` | `src/widgets/panes/core/SplitTree.cpp:42` |
| `SplitTree::leafCount` | method | `include/widgets/panes/core/SplitTree.h:24` | `src/widgets/panes/core/SplitTree.cpp:50` |
| `SplitTree::layout` | method | `include/widgets/panes/core/SplitTree.h:26` | `src/widgets/panes/core/SplitTree.cpp:61` |
| `SplitTree::sashes` | method | `include/widgets/panes/core/SplitTree.h:27` | `src/widgets/panes/core/SplitTree.cpp:72` |
| `SplitTree::dragSash` | method | `include/widgets/panes/core/SplitTree.h:28` | `src/widgets/panes/core/SplitTree.cpp:86` |
| `SplitTree::neighbor` | method | `include/widgets/panes/core/SplitTree.h:29` | `src/widgets/panes/core/SplitTree.cpp:97` |
| `SplitTree::resize` | method | `include/widgets/panes/core/SplitTree.h:30` | `src/widgets/panes/core/SplitTree.cpp:146` |
| `SplitTree::isLeaf` | static method (private) | `include/widgets/panes/core/SplitTree.h:49` | `src/widgets/panes/core/SplitTree.cpp:175` |
| `SplitTree::extent` | static method (private) | `include/widgets/panes/core/SplitTree.h:50` | `src/widgets/panes/core/SplitTree.cpp:179` |
| `SplitTree::firstExtent` | static method (private) | `include/widgets/panes/core/SplitTree.h:51` | `src/widgets/panes/core/SplitTree.cpp:183` |
| `SplitTree::splitRect` | static method (private) | `include/widgets/panes/core/SplitTree.h:52` | `src/widgets/panes/core/SplitTree.cpp:190` |
| `SplitTree::setFirstExtent` | static method (private) | `include/widgets/panes/core/SplitTree.h:53` | `src/widgets/panes/core/SplitTree.cpp:205` |
| `SplitTree::visit` | method (private) | `include/widgets/panes/core/SplitTree.h:55` | `src/widgets/panes/core/SplitTree.cpp:215` |
| `SplitTree::find` | method (private) | `include/widgets/panes/core/SplitTree.h:56` | `src/widgets/panes/core/SplitTree.cpp:227` |
| `SplitTree::parentOf` | method (private) | `include/widgets/panes/core/SplitTree.h:57` | `src/widgets/panes/core/SplitTree.cpp:235` |
| `SplitTree::nodeAt` | method (private) | `include/widgets/panes/core/SplitTree.h:58` | `src/widgets/panes/core/SplitTree.cpp:246` |
| `SplitTree::path` | method (private) | `include/widgets/panes/core/SplitTree.h:59` | `src/widgets/panes/core/SplitTree.cpp:261` |
| `SplitTree::Node` | struct (private: `leaf`, `orientation`, `ratio`, `first`, `second`) | `include/widgets/panes/core/SplitTree.h:33` | — |
| `SplitTree::Step` | struct (private: `node`, `rect`, `in_first`) | `include/widgets/panes/core/SplitTree.h:41` | — |
| `SplitTree::Visitor` | type alias (private) | `include/widgets/panes/core/SplitTree.h:47` | — |
| `SplitTree::root` | member | `include/widgets/panes/core/SplitTree.h:61` | — |
