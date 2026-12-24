# Verification in Lean

[← Architecture](../ARCHITECTURE.md)

`verification/` is a Lean 4 project that models part of the C++ code and proves properties of the model. It covers `Grid`, the alternate screen (`src/widgets/terminal/core/layers/Grid.cpp`).

Lean cannot read C++, so there are two separate pieces of evidence:

1. **Proofs about a model.** `verification/Verification/Grid.lean` restates each `Grid` method as a pure Lean function, following the C++ line by line. `verification/Verification/GridProofs.lean` proves theorems about those functions. Lean checks every proof.
2. **A cross-check that the model matches the C++.** `verification/cross/check.py` runs the same random operation sequences (including random pens: default, palette and RGB colours, attribute bits) through the Lean model and the real C++ `Grid` and compares the final cells, with their styles, and the cursor. This is testing, not proof. It is what ties the theorems to the real code.

## The model

| C++ | Lean |
|---|---|
| `Cell`, `CellWidth` | `Cell`, with keycode `'\x00'` for empty, a `style : Style`, a `width : CellWidth` (`narrow`, `wide`, `spacer`) and `combining : List Char` |
| `Color`, `Style` | `inductive Color` (`default`, `indexed n`, `rgb r g b`) and `structure Style` with the same fields |
| `Screen::setPen`, `Screen::blankCell` | `Grid.pen`, `Grid.setPen`, `Grid.blankCell` (`Cell.blankWith pen`: keycode 0, the pen's background only) |
| `EraseMode` | `EraseMode`, plus `other` for any parameter without a name (`EraseMode.ofInt` is the `static_cast`) |
| `Grid` members | `structure Grid`: `rows`, `cols`, `cells : List (List Cell)`, `cursorRow`, `cursorCol`, `pendingWrap`, `pen` (in C++ inherited from `Screen`), `topMargin`, `bottomMargin` |
| each method | one function `Grid → Grid` (`putChar c w`, `combineChar`, `lineFeed`, `reverseIndex`, `moveCursor`, `eraseInLine`, `deleteChars`, `insertChars`, `eraseChars`, `setScrollRegion`, `insertRows`, `deleteRows`, `scrollRegionUp`, `scrollRegionDown`, `resize`, …) |
| `Grid::breakWide` | `breakWide`, with `breakWideRow` on one row; `clearRow`, `deleteChars` and `insertChars` are `breakWide` at the edges followed by `clearRowPlain`, `deleteCharsPlain` or `insertCharsPlain`, the cell work alone |
| `Grid::shiftUp`, `Grid::shiftDown`, `Grid::regionCount` | `shiftUp`, `shiftDown`, `regionCount`, written with `eraseRange` and `insertAt`, which are `std::vector::erase` and `insert` on a list |
| a call to a public method | `Op`, applied by `Grid.step`; `Grid.run` applies a list of them |

Sizes and the cursor are `Nat`. Arguments that the C++ code clamps take an `Int` and clamp it the same way: `clampTo` is `std::clamp(x, 0, n - 1)`, and `atLeastOne` is `std::max(1, n)`. `putChar` is split into its steps (`takeWrap`, `wrapFor`, `writeChar`, `advanceBy`) so each can be reasoned about on its own.

## What is proved

**Well-formedness.** `Grid.WF g` says the grid has `rows ≥ 1` rows of `cols ≥ 1` cells, the cursor is on it, and `topMargin ≤ bottomMargin < rows`. Every operation keeps it (`step_wf`, built from one `*_wf` lemma per operation), so `init_run_wf` holds: any sequence of operations, starting from the constructor with any sizes, leaves a well-formed grid. For the C++ code, this means no `Grid` operation can index outside `cells`.

**What each operation does.** `Grid.cell g r c` is the cell at row `r`, column `c`, or `none` off the grid. The theorems about the range operations (`clearRow`, the erases, `deleteChars`, `insertChars`) assume `Grid.Narrow g`, a grid with no wide characters: there `breakWide` changes nothing (`breakWide_of_narrow`), and the operation equals its `Plain` form (`clearRow_of_narrow`, `deleteChars_of_narrow`, `insertChars_of_narrow`). With wide characters, only well-formedness is proved; the cross-check covers the rest.

| Theorem | Statement |
|---|---|
| `eraseInLine_toEnd` | `EL 0` blanks the cursor's row from the cursor to the end; every other cell is unchanged |
| `eraseInLine_toStart` | `EL 1` blanks the cursor's row from the start up to and including the cursor; every other cell is unchanged |
| `eraseInLine_all` | `EL 2` blanks the cursor's row; every other cell is unchanged |
| `eraseInLine_other` | `EL` with any other parameter changes nothing |
| `eraseInDisplay_all` | `ED 2` blanks every cell |
| `deleteChars_cursor_row` | `DCH n` turns the cursor's row into `take col ++ drop (col + k) ++ k blanks`, with `k = min n (cols - col)` (`deleteCount_eq`) |
| `deleteChars_other_row` | `DCH n` leaves every other row unchanged |
| `deleteChars_prefix` | `DCH n` leaves the cells left of the cursor unchanged |
| `deleteChars_row_length` | after `DCH n`, every row is still `cols` long |
| `moveCursor_spec` | `moveCursor` sets the cursor to the clamped target and leaves the cells alone; `clampTo_of_lt`, `clampTo_of_neg` and `clampTo_of_ge` give the three cases |
| `putChar_writes` | without a pending wrap, `putChar` of a narrow character writes it under the cursor, with the pen as its style |
| `blankCell_spec` | an erased cell has keycode 0 and only the pen's background (background color erase); the erase, `deleteChars` and scroll theorems are stated with `g.blankCell` |
| `setPen_spec` | `setPen` changes only the pen |
| `shiftUp_cells` | `shiftUp top n`, row by row: rows outside `[top, bottomMargin]` are unchanged; inside, row `r` holds old row `r + k` while that is in the region, and the last `k` rows are blank (`k = regionCount top n`) |
| `shiftDown_cells` | `shiftDown top n`, row by row: rows outside `[top, bottomMargin]` are unchanged; inside, the first `k` rows from `top` are blank and row `r` holds old row `r - k` |
| `lineFeed_at_bottom` | a line feed on the bottom margin scrolls only the region up one row; rows outside the margins are unchanged |
| `lineFeed_not_bottom` | a line feed anywhere else leaves the cells unchanged |
| `reverseIndex_at_top` | `ESC M` on the top margin scrolls only the region down one row, with a blank row at the top margin |
| `reverseIndex_not_top` | `ESC M` anywhere else moves the cursor up one row (not past row 0) and leaves the cells unchanged |
| `setScrollRegion_spec` | `DECSTBM` with clamped `top < bottom` sets the margins and homes the cursor without touching the cells; otherwise it changes nothing |
| `insertRows_in_region`, `deleteRows_in_region` | `IL n` / `DL n` with the cursor in the region are `shiftDown` / `shiftUp` from the cursor row, and the cursor goes to column 0 |
| `insertRows_outside`, `deleteRows_outside`, `scrollRegion_outside` | `IL`, `DL`, `SU` and `SD` never change a row outside the margins |
| `eraseChars_cell` | `ECH n` blanks exactly the cells `[col, col + k)` of the cursor's row, `k = min n (cols - col)` |
| `insertChars_cursor_row` | `ICH n`, cell by cell on the cursor's row: cells left of the cursor stay, `k` blanks follow, then the old cells from the cursor, cut off at `cols` |

The theorems depend only on Lean's standard axioms (`propext`, `Classical.choice`, `Quot.sound`). None uses `sorry`.

## What is not covered

- The theorems are about the Lean model. That the model matches `Grid.cpp` rests on reading the two side by side and on the cross-check, which samples random sequences (sizes from 1 to 7, coordinates out of range and negative) but cannot try every input.
- `Grid::cellAt` and `Grid::cursor` are only used by the cross-check, not modelled as theorems.
- `LineBuffer`, `Screen`'s handlers, `RenderGrid`, `PtyParser` and `ParsedAnsi` are not modelled.

## Running it

Lean is installed with `brew install elan-init` and `elan default stable`. The project pins its Lean version in `verification/lean-toolchain`.

```
cd verification && lake build             # checks every proof and builds gridsim
python3 verification/cross/check.py       # from the repository root; --runs N, --seed S
```

`check.py` builds `gridsim` (the model) and `build/verification/grid_driver` (the C++ `Grid`), runs both on each sequence, and prints the first mismatch, if any. Both read the same text format: a first line `init <rows> <cols>`, then one operation per line (`put <codepoint> <width>`, `comb <codepoint>`, `lf`, `ri`, `cr`, `bs`, `move <r> <c>`, `el <n>`, `ed <n>`, `dch <n>`, `ich <n>`, `ech <n>`, `region <top> <bottom>`, `il <n>`, `dl <n>`, `su <n>`, `sd <n>`, `resize <r> <c>`, `pen …`). Both print `rows cols cursorRow cursorCol`, then one line per row with each cell's keycode, colours, attributes, width and combining marks. The generator sends ASCII (`put c 1`), Hangul syllables as wide characters (`put c 2`) and marks from U+0300–U+036F (`comb`).

When `Grid.cpp` changes, change the model to match, rerun `lake build` to see which proofs break, and rerun `check.py`.
