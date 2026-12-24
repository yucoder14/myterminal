# `include/layers/LineBuffer.h` / `src/layers/LineBuffer.cpp`

[Back to the index](../../MAP.md)

| Symbol | Kind | Declared | Defined |
|---|---|---|---|
| `LineBuffer` | class | `include/layers/LineBuffer.h:12` | — |
| `LineBuffer::LineBuffer` | constructor | `include/layers/LineBuffer.h:14` | `src/layers/LineBuffer.cpp:7` |
| `LineBuffer::putChar` | override | `include/layers/LineBuffer.h:16` | `src/layers/LineBuffer.cpp:183` |
| `LineBuffer::combineChar` | override | `include/layers/LineBuffer.h:17` | `src/layers/LineBuffer.cpp:207` |
| `LineBuffer::lineFeed` | override | `include/layers/LineBuffer.h:18` | `src/layers/LineBuffer.cpp:223` |
| `LineBuffer::reverseIndex` | override | `include/layers/LineBuffer.h:19` | `src/layers/LineBuffer.cpp:240` |
| `LineBuffer::carriageReturn` | override | `include/layers/LineBuffer.h:20` | `src/layers/LineBuffer.cpp:251` |
| `LineBuffer::backspace` | override | `include/layers/LineBuffer.h:21` | `src/layers/LineBuffer.cpp:257` |
| `LineBuffer::moveCursor` | override | `include/layers/LineBuffer.h:22` | `src/layers/LineBuffer.cpp:266` |
| `LineBuffer::eraseInLine` | override | `include/layers/LineBuffer.h:23` | `src/layers/LineBuffer.cpp:288` |
| `LineBuffer::eraseInDisplay` | override | `include/layers/LineBuffer.h:24` | `src/layers/LineBuffer.cpp:324` |
| `LineBuffer::deleteChars` | override | `include/layers/LineBuffer.h:25` | `src/layers/LineBuffer.cpp:383` |
| `LineBuffer::insertChars` | override | `include/layers/LineBuffer.h:26` | `src/layers/LineBuffer.cpp:407` |
| `LineBuffer::eraseChars` | override | `include/layers/LineBuffer.h:27` | `src/layers/LineBuffer.cpp:434` |
| `LineBuffer::setScrollRegion` | override | `include/layers/LineBuffer.h:28` | `src/layers/LineBuffer.cpp:442` |
| `LineBuffer::insertRows` | override | `include/layers/LineBuffer.h:29` | `src/layers/LineBuffer.cpp:449` |
| `LineBuffer::deleteRows` | override | `include/layers/LineBuffer.h:30` | `src/layers/LineBuffer.cpp:452` |
| `LineBuffer::scrollRegionUp` | override | `include/layers/LineBuffer.h:31` | `src/layers/LineBuffer.cpp:455` |
| `LineBuffer::scrollRegionDown` | override | `include/layers/LineBuffer.h:32` | `src/layers/LineBuffer.cpp:458` |
| `LineBuffer::cellAt` | override | `include/layers/LineBuffer.h:34` | `src/layers/LineBuffer.cpp:461` |
| `LineBuffer::cursor` | override | `include/layers/LineBuffer.h:35` | `src/layers/LineBuffer.cpp:478` |
| `LineBuffer::resize` | override | `include/layers/LineBuffer.h:36` | `src/layers/LineBuffer.cpp:496` |
| `LineBuffer::rowCount` | override | `include/layers/LineBuffer.h:37` | `src/layers/LineBuffer.cpp:492` |
| `LineBuffer::Row` | type alias | `include/layers/LineBuffer.h:39` | — |
| `LineBuffer::screenTop` | method | `include/layers/LineBuffer.h:41` | `src/layers/LineBuffer.cpp:502` |
| `LineBuffer::rowAbove` | method | `include/layers/LineBuffer.h:42` | `src/layers/LineBuffer.cpp:506` |
| `LineBuffer::rowBelow` | method | `include/layers/LineBuffer.h:43` | `src/layers/LineBuffer.cpp:519` |
| `LineBuffer::rowExists` | method | `include/layers/LineBuffer.h:44` | `src/layers/LineBuffer.cpp:532` |
| `LineBuffer::cellAtRow` | method | `include/layers/LineBuffer.h:45` | `src/layers/LineBuffer.cpp:536` |
| `LineBuffer::cursorRow` | method | `include/layers/LineBuffer.h:46` | `src/layers/LineBuffer.cpp:553` |
| `LineBuffer::clampRow` | method | `include/layers/LineBuffer.h:47` | `src/layers/LineBuffer.cpp:557` |
| `LineBuffer::revision` | method | `include/layers/LineBuffer.h:48` | `src/layers/LineBuffer.cpp:563` |
| `LineBuffer::historyEpoch` | method | `include/layers/LineBuffer.h:49` | `src/layers/LineBuffer.cpp:567` |
| `LineBuffer::Line` | struct | `include/layers/LineBuffer.h:52` | — |
| `LineBuffer::pendingWrapActive` | method | `include/layers/LineBuffer.h:57` | `src/layers/LineBuffer.cpp:45` |
| `LineBuffer::cursorSegment` | method | `include/layers/LineBuffer.h:58` | `src/layers/LineBuffer.cpp:50` |
| `LineBuffer::cursorColumn` | method | `include/layers/LineBuffer.h:59` | `src/layers/LineBuffer.cpp:57` |
| `LineBuffer::segmentEnd` | method | `include/layers/LineBuffer.h:60` | `src/layers/LineBuffer.cpp:11` |
| `LineBuffer::segmentBegin` | method | `include/layers/LineBuffer.h:61` | `src/layers/LineBuffer.cpp:21` |
| `LineBuffer::segmentOf` | method | `include/layers/LineBuffer.h:62` | `src/layers/LineBuffer.cpp:32` |
| `LineBuffer::contentRows` | method | `include/layers/LineBuffer.h:63` | `src/layers/LineBuffer.cpp:65` |
| `LineBuffer::lineRows` | method | `include/layers/LineBuffer.h:64` | `src/layers/LineBuffer.cpp:79` |
| `LineBuffer::layout` | method | `include/layers/LineBuffer.h:65` | `src/layers/LineBuffer.cpp:87` |
| `LineBuffer::markDirty` | method | `include/layers/LineBuffer.h:66` | `src/layers/LineBuffer.cpp:105` |
| `LineBuffer::setCell` | method | `include/layers/LineBuffer.h:67` | `src/layers/LineBuffer.cpp:110` |
| `LineBuffer::recountWide` | method | `include/layers/LineBuffer.h:68` | `src/layers/LineBuffer.cpp:121` |
| `LineBuffer::breakWide` | method | `include/layers/LineBuffer.h:69` | `src/layers/LineBuffer.cpp:128` |
| `LineBuffer::truncateLine` | method | `include/layers/LineBuffer.h:70` | `src/layers/LineBuffer.cpp:148` |
| `LineBuffer::blankRange` | method | `include/layers/LineBuffer.h:71` | `src/layers/LineBuffer.cpp:154` |
| `LineBuffer::appendEmptyLines` | method | `include/layers/LineBuffer.h:72` | `src/layers/LineBuffer.cpp:171` |
