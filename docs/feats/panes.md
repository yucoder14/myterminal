# Split panes

[← Architecture](../../ARCHITECTURE.md)

A tab can hold several terminals side by side or stacked, like tmux. The terminals of a tab live in a `MultiPane`, which lays them out with a wx-free `SplitTree`. Windows opened with `--single` use a `SinglePane` instead, which has none of this.

| Key | Action |
|---|---|
| Option+: | Split the active pane in half vertically: top and bottom (the new pane is below) |
| Option+" | Split the active pane in half horizontally: side by side (the new pane is on the right) |
| Option+arrow | Focus the pane in that direction |
| Ctrl+Option+arrow | Move the active pane's divider one cell in that direction |
| Mouse drag on a divider | Move that divider |
| Option+n | Normalize: give the panes of each row or column equal sizes; with two or more panes selected, only the selected ones |
| Shift+arrow | Add the active pane and its neighbour in that direction to the selection, and focus the neighbour |
| Shift+click | Toggle the clicked pane in the selection |
| Option+s | Toggle sync: keystrokes typed in a synced pane go to every synced pane |
| ⌘W | Close the active pane |
| Shell → Split Top and Bottom / Split Side by Side | The same splits as Option+: and Option+", from the menu |

## Who does what

| Piece | File | Job |
|---|---|---|
| `MultiPane` | `include/widgets/panes/MultiPane.h`, `src/widgets/panes/MultiPane.cpp` | The `Pane` of every tab. Owns its terminals (in `Pane::terminals`), places them by hand, handles the pane keys and the divider drag, paints the dividers and frames. |
| `SplitTree` | `include/widgets/panes/core/SplitTree.h`, `src/widgets/panes/core/SplitTree.cpp` | wx-free binary tree. A leaf is a terminal id (`wxWindow::GetId()`); a split has an `Orientation` and a `ratio`. Computes every pane's rect, the dividers, neighbours and resizing. |
| `Panes.h` | `include/widgets/panes/core/Panes.h` | `Orientation`, `Direction`, `Rect`, `Sash`, the sizes (`SASH_PIXELS`, `FRAME_PIXELS`, `MIN_PANE_PIXELS`), the keys (`PREFIX_KEY`, `SPLIT_STACKED_KEY`, `SPLIT_SIDE_BY_SIDE_KEY`, `SYNC_KEY`) and the frame colours. |
| `wxTerminal` | `src/widgets/terminal/wxTerminal.cpp` | Offers each typed key to its pane (`EVT_TERMINAL_KEY`) before typing it (`type`), reports Shift+clicks (`EVT_TERMINAL_SHIFT_CLICK`), and gives its `cellSize()`. |
| `Pane` | `src/widgets/panes/Pane.cpp` | `closeActive()` for ⌘W, `split(Orientation)` for the menu (a no-op in `Pane`, so `SinglePane` ignores it), and the `terminalRemoved` hook called before a terminal is destroyed. |

`SplitTree` uses only the standard library, so the layout can be checked without a GUI. It never sees a `wxTerminal`, only ids.

## Layout

The tree's leaves are panes; each split divides its rect along its orientation: `STACKED` gives a top and a bottom part, `SIDE_BY_SIDE` a left and a right part. The first child gets `ratio` of the space left after a `SASH_PIXELS` gap, rounded and clamped so each side keeps at least `MIN_PANE_PIXELS` (or half the space, if that is less). A new split starts at `HALF`.

`MultiPane::relayout` asks `tree.layout(area())` for each leaf's rect and calls `SetSize` on its terminal. `area()` is the client area inset by `FRAME_PIXELS`, so every pane has a margin of half a gap on each side for its frame. `relayout` runs on `wxEVT_SIZE` and after every split, close, drag or resize. Each terminal's own `onResize` then fits its grid to the new size and, if the rows or columns changed, sends the new size to its shell (`Shell::setWindowSize`), which delivers `SIGWINCH` to the program.

```mermaid
sequenceDiagram
    participant U as user
    participant T as wxTerminal (focused)
    participant M as MultiPane
    participant S as SplitTree
    participant N as new wxTerminal
    U->>T: Option+:
    T->>M: wxEVT_CHAR_HOOK (propagates, handled, nothing typed)
    M->>N: addTerminal (make_unique, spawns bash)
    M->>S: split(active, new id, STACKED)
    M->>S: layout(area)
    M->>T: SetSize (top half)
    M->>N: SetSize (bottom half)
    T->>T: onResize, Shell::setWindowSize
    N->>N: onResize, Shell::setWindowSize
    M->>N: SetFocus
```

## Painting

`MultiPane` has `wxBG_STYLE_PAINT`; its own client area is only the gaps and the margin around the terminals. With one pane, `onPaint` fills it with the terminal background, so a tab with one pane looks like a plain terminal. With several, it fills it with `DIVIDER_COLOUR` and draws a frame `FRAME_PIXELS` wide in the margin around: each synced pane (`SYNCED_COLOUR`), else each selected pane (`SELECTED_COLOUR`), else the active pane (`ACTIVE_COLOUR`). Two neighbouring frames fill the gap between their panes exactly.

## Keys

Pane keys arrive two ways, because macOS sends some as key codes and some only as characters.

- **`wxEVT_CHAR_HOOK`.** wx sends it to the focused terminal first and lets it propagate up, so `MultiPane::onCharHook` sees every key before the terminal does. It matches the arrows (`arrowDirection`) with `wxMOD_ALT` (focus), `wxMOD_ALT | wxMOD_RAW_CONTROL` (resize) or `wxMOD_SHIFT` (select), key code `SYNC_KEY` with `wxMOD_ALT` (sync), key code `NORMALIZE_KEY` with `wxMOD_ALT` (normalize), and the split keys (`isSplitKey`). Option composes a character on macOS (Option+s is ß, Option+: is Ú), so these are matched on the key event, not on a `wxEVT_CHAR`. `isSplitKey` takes Option alone or Option+Shift, and accepts either the shifted character (`SPLIT_STACKED_KEY` `:`, `SPLIT_SIDE_BY_SIDE_KEY` `"`) as the Unicode key or key code, or the unshifted key code (`SPLIT_STACKED_UNSHIFTED_KEY` `;`, `SPLIT_SIDE_BY_SIDE_UNSHIFTED_KEY` `'`) with Shift held, since wx may report either. The unshifted keys are those of a US layout. A matched key is consumed, so no `wxEVT_CHAR` follows; any other key is `Skip()`ped and goes on to the terminal. In wx, `wxMOD_RAW_CONTROL` is the Control key and `wxMOD_CONTROL` is ⌘.
- **`EVT_TERMINAL_KEY`.** `wxTerminal::processKeyPress` copies its `wxEVT_CHAR` event as `EVT_TERMINAL_KEY`, sets itself as the event object, turns propagation on (`ResumePropagation(wxEVENT_PROPAGATE_MAX)`, since key events do not propagate by default) and processes it. If nothing handles it, the terminal calls `type(event)`, which is the old `processKeyPress`: encode the key with this terminal's modes and write it to its shell. `MultiPane::onTerminalKey` handles sync here: it delivers the key (`deliver`). If its terminal is synced, `type(event)` is called on every synced terminal and the key is consumed; if not, it is skipped and the terminal types it itself.

Each synced terminal encodes the key itself, so an arrow key reaches vim in application cursor mode as `ESC O A` and bash as `ESC [ A` at the same time.

## Menu

The Shell menu has Split Top and Bottom (`ID_SPLIT_STACKED`) and Split Side by Side (`ID_SPLIT_SIDE_BY_SIDE`), with no shortcut. `MyTerminalApp::bindMenu` calls `pages.current()->split(orientation)`. `Pane::split` is virtual and does nothing; `MultiPane::split` overrides it and splits the active pane, exactly as Option+: and Option+" do. In a `--single` window the items do nothing.

## Focus and navigation

`active_id` is the focused pane. `wxEVT_CHILD_FOCUS` propagates from a terminal that gets the focus (a click, ⌘-switching tabs) to `MultiPane::onChildFocus`, which updates `active_id` and repaints the frames; it calls `Skip()`, so the notebook still sees it. `activeTerminal()` returns the active terminal, which is what `Pane::SetFocus` and ⌘W use.

`SplitTree::neighbor(leaf, direction, area)` lays the tree out and picks, among the panes entirely on that side of the active one and overlapping it on the other axis, the closest; ties go to the one with the most overlap. Option+arrow focuses it (`focusPane`), and nothing happens at an edge.

## Resizing

- **Keys.** `SplitTree::resize(leaf, direction, pixels, area)` walks the path from the root to the leaf (`path`, which records each split's rect and which side the leaf is on). For Right/Down it looks, nearest first, for a split of the matching orientation with the leaf on its first side (the divider on the leaf's right or bottom edge); for Left/Up, on its second side. If there is none (the pane is at that edge), it takes the divider on the other edge. It moves that divider by `pixels` in the arrow's direction through `setFirstExtent`, which clamps and stores the new ratio. `MultiPane::resizeActive` passes the terminal's `cellSize()`, so one key press moves one column or one row, as in tmux's `resize-pane`.
- **Mouse.** `SplitTree::sashes(area)` lists each split's gap as a `Sash` with its preorder index (`node`). `MultiPane::sashAt` hit-tests them: `onMouseMotion` sets a resize cursor over a divider, and `onMouseDown` on one stores it in `dragging` and captures the mouse. While dragging, `onMouseMotion` calls `dragSash(node, position, area)`, which finds the split by index (`nodeAt`) and sets its first side so the divider is centred on the pointer, then relayouts. `onMouseUp` and `wxEVT_MOUSE_CAPTURE_LOST` end the drag. The gaps belong to `MultiPane`, not to a terminal, so mouse events there reach it directly.

- **Normalize.** Option+n calls `SplitTree::normalize(area, panes)` and relayouts. `panes` is the selection when it holds at least two panes, else empty, which means every pane. `normalizeNode` works on chains: a split and its descendants of the same orientation, flattened by `segments` into the row (or column) of segments they divide, where a segment is a leaf or a split of the other orientation. In each chain, the segments that contain a pane of `panes` (all of them, when `panes` is empty) share the space they take up together equally, and the other segments keep their size. `applyExtents` turns the new segment sizes back into each split's ratio, top-down, counting the `SASH_PIXELS` gaps between segments, and `normalizeNode` then repeats inside each segment. So with nothing selected, three panes side by side each get a third and `A | (B over C)` gets halves with B and C sharing their column equally; with A and C selected in `A | B | (C over D)`, A and the C-over-D column become equal while B keeps its width, and C and D are left as they are, since D is not selected. Rounding makes sizes differ by a pixel or two.

## Selection and sync

`selected` and `synced` are sets of terminal ids.

- **Shift+arrow** (`extendSelection`) adds the active pane if the selection is empty, then the neighbour in that direction, and focuses the neighbour.
- **Shift+click.** `wxTerminal::onMouseButton` sends `EVT_TERMINAL_SHIFT_CLICK` for a left press with Shift, and stops there if it was handled (so the click neither focuses the pane nor reaches a program that asked for mouse reports). `MultiPane::onShiftClick` adds the active pane if the selection is empty, then toggles the clicked one. In a `SinglePane` nothing handles it and the click behaves as before.
- **Option+s** (`toggleSync`). If sync is on, it clears `synced` and `selected`. Otherwise `synced` becomes the selection if it holds at least two panes, or every pane of the tab.

New panes are not added to an active sync. Sync is per tab.

## Closing

⌘W calls `Pane::closeActive()`, which posts `EVT_TERMINAL_CLOSE_REQUEST` for the active terminal, the same request a terminal posts when its shell exits. `Pane::onTerminalCloseRequest` calls the `terminalRemoved` hook before erasing the terminal. `MultiPane::terminalRemoved` picks the pane to focus next (its neighbour to the left, above, right or below, else the first leaf), removes the leaf from the tree (`SplitTree::remove` puts its sibling subtree in the parent's place, so the sibling takes the whole space), drops it from `selected` and `synced`, relayouts and focuses the next pane. The last pane is not removed from the tree; the pane is then empty and asks its container to close the tab, as described in [tabs.md](tabs.md#closing).
