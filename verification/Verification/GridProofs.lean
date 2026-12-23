import Verification.Grid

/-!
# Proofs about the `Grid` model

* `Grid.WF`: the grid is `rows × cols`, the cursor is on it, and the scroll region
  `[topMargin, bottomMargin]` is a range of its rows.
  Every operation keeps it (`step_wf`), so any sequence of operations from the
  constructor does too (`init_run_wf`).
* What each operation does to the cells: `deleteChars`, `eraseInLine`,
  `eraseInDisplay .all`, `putChar`, `moveCursor`. The range operations are stated for grids with
  no wide characters (`Grid.Narrow`): there breaking wide characters at the edges changes nothing
  (`breakWide_of_narrow`).
-/

namespace Verification

/-! ## Helpers -/

theorem length_mapRowsWhere (cells : List (List Cell)) (p : Nat → Bool) (f : List Cell → List Cell) :
    (mapRowsWhere cells p f).length = cells.length := by
  simp [mapRowsWhere]

theorem getElem?_mapRowsWhere (cells : List (List Cell)) (p : Nat → Bool) (f : List Cell → List Cell)
    (i : Nat) : (mapRowsWhere cells p f)[i]? = cells[i]?.map (fun row => if p i then f row else row) := by
  simp [mapRowsWhere, List.getElem?_mapIdx]

theorem rows_mapRowsWhere {cells : List (List Cell)} {n : Nat} (p : Nat → Bool) (f : List Cell → List Cell)
    (hcells : ∀ row ∈ cells, row.length = n) (hf : ∀ row : List Cell, row.length = n → (f row).length = n) :
    ∀ row ∈ mapRowsWhere cells p f, row.length = n := by
  intro row hrow
  obtain ⟨i, hi, rfl⟩ := List.getElem_of_mem hrow
  have hi' : i < cells.length := by simpa [length_mapRowsWhere] using hi
  have h := getElem?_mapRowsWhere cells p f i
  rw [List.getElem?_eq_getElem hi, List.getElem?_eq_getElem hi'] at h
  simp only [Option.map_some, Option.some.injEq] at h
  rw [h]
  have hrow' := hcells _ (List.getElem_mem hi')
  split
  · exact hf _ hrow'
  · exact hrow'

theorem length_clearRange (row : List Cell) (b e : Nat) (blank : Cell) :
    (clearRange row b e blank).length = row.length := by
  simp [clearRange]

theorem getElem?_clearRange (row : List Cell) (b e j : Nat) (blank : Cell) :
    (clearRange row b e blank)[j]? = if b ≤ j ∧ j < e then row[j]?.map (fun _ => blank) else row[j]? := by
  simp only [clearRange, List.getElem?_mapIdx]
  cases row[j]? <;> simp <;> split <;> simp_all

theorem length_resizeList {α : Type} (l : List α) (n : Nat) (d : α) : (resizeList l n d).length = n := by
  simp [resizeList]
  omega

theorem atLeastOne_pos (n : Int) : 0 < atLeastOne n := by
  simp [atLeastOne]
  omega

theorem clampTo_lt (x : Int) {n : Nat} (hn : 0 < n) : clampTo x n < n := by
  simp [clampTo]
  omega

theorem clampTo_of_lt (x : Int) {n : Nat} (h0 : 0 ≤ x) (hx : x < n) : clampTo x n = x.toNat := by
  simp [clampTo]
  omega

theorem clampTo_of_neg (x : Int) (n : Nat) (hx : x < 0) : clampTo x n = 0 := by
  simp [clampTo]
  omega

theorem clampTo_of_ge (x : Int) {n : Nat} (hn : 0 < n) (hx : (n : Int) ≤ x) : clampTo x n = n - 1 := by
  simp [clampTo]
  omega

theorem length_eraseRange {α : Type} (l : List α) (at_ k : Nat) :
    (eraseRange l at_ k).length = min at_ l.length + (l.length - (at_ + k)) := by
  simp [eraseRange]

theorem length_insertAt {α : Type} (l : List α) (at_ : Nat) (xs : List α) :
    (insertAt l at_ xs).length = min at_ l.length + xs.length + (l.length - at_) := by
  simp [insertAt]
  omega

theorem mem_eraseRange {α : Type} {l : List α} {at_ k : Nat} {x : α} (hx : x ∈ eraseRange l at_ k) : x ∈ l := by
  simp only [eraseRange, List.mem_append] at hx
  rcases hx with hx | hx
  · exact List.mem_of_mem_take hx
  · exact List.mem_of_mem_drop hx

theorem mem_insertAt {α : Type} {l : List α} {at_ : Nat} {xs : List α} {x : α} (hx : x ∈ insertAt l at_ xs) :
    x ∈ l ∨ x ∈ xs := by
  simp only [insertAt, List.mem_append] at hx
  rcases hx with (hx | hx) | hx
  · exact .inl (List.mem_of_mem_take hx)
  · exact .inr hx
  · exact .inl (List.mem_of_mem_drop hx)

theorem getElem?_eraseRange {α : Type} (l : List α) {at_ k : Nat} (h : at_ + k ≤ l.length) (i : Nat) :
    (eraseRange l at_ k)[i]? = if i < at_ then l[i]? else l[i + k]? := by
  unfold eraseRange
  rw [List.getElem?_append]
  simp only [List.length_take, List.getElem?_take, List.getElem?_drop]
  by_cases hi : i < at_
  · have hm : i < min at_ l.length := by omega
    simp only [hi, hm, ↓reduceIte]
  · have hm : ¬ i < min at_ l.length := by omega
    simp only [hi, hm, ↓reduceIte]
    congr 1
    omega

theorem getElem?_insertAt {α : Type} (l : List α) {at_ : Nat} (xs : List α) (h : at_ ≤ l.length) (i : Nat) :
    (insertAt l at_ xs)[i]? =
      if i < at_ then l[i]? else if i < at_ + xs.length then xs[i - at_]? else l[i - xs.length]? := by
  unfold insertAt
  rw [List.getElem?_append]
  simp only [List.length_append, List.length_take, List.getElem?_drop]
  by_cases hi : i < at_
  · have hm : i < min at_ l.length + xs.length := by omega
    have hm' : i < (List.take at_ l).length := by simp; omega
    simp only [hi, hm, ↓reduceIte, List.getElem?_append_left hm', List.getElem?_take]
  · by_cases hj : i < at_ + xs.length
    · have hm : i < min at_ l.length + xs.length := by omega
      have hm' : (List.take at_ l).length ≤ i := by simp; omega
      simp only [hi, hj, hm, ↓reduceIte, List.getElem?_append_right hm', List.length_take]
      congr 1
      omega
    · have hm : ¬ i < min at_ l.length + xs.length := by omega
      simp only [hi, hj, hm, ↓reduceIte]
      congr 1
      omega

theorem mapRowsWhere_of_id {cells : List (List Cell)} (p : Nat → Bool) {f : List Cell → List Cell}
    (hf : ∀ row ∈ cells, f row = row) : mapRowsWhere cells p f = cells := by
  apply List.ext_getElem?
  intro i
  rw [getElem?_mapRowsWhere]
  cases hrow : cells[i]? with
  | none => rfl
  | some row =>
    have := hf row (List.mem_of_getElem? hrow)
    simp only [Option.map_some]
    split <;> simp_all

theorem length_breakWideRow (row : List Cell) (col : Nat) (blank : Cell) :
    (breakWideRow row col blank).length = row.length := by
  unfold breakWideRow
  split
  · split <;> simp
  · split <;> simp
  · rfl

/-- A row with no wide characters has nothing to break. -/
theorem breakWideRow_of_narrow {row : List Cell} (hn : ∀ x ∈ row, x.width = .narrow) (col : Nat) (blank : Cell) :
    breakWideRow row col blank = row := by
  unfold breakWideRow
  have hw : widthAt row col = none ∨ widthAt row col = some .narrow := by
    unfold widthAt
    cases hx : row[col]? with
    | none => simp
    | some x => simp [hn x (List.mem_of_getElem? hx)]
  rcases hw with hw | hw <;> rw [hw]

theorem length_updateAt (row : List Cell) (i : Nat) (f : Cell → Cell) : (updateAt row i f).length = row.length := by
  unfold updateAt
  split <;> simp

theorem length_dropCutWide (row : List Cell) (cols : Nat) : (dropCutWide row cols).length = row.length := by
  unfold dropCutWide
  split <;> simp

theorem length_deleteRow (row : List Cell) (at_ count : Nat) (blank : Cell) (h : at_ + count ≤ row.length) :
    (Grid.deleteRow row at_ count blank).length = row.length := by
  simp [Grid.deleteRow, blankRow]
  omega

/-! ## Well-formedness -/

/-- The grid holds exactly `rows` rows of `cols` cells, and the cursor is on it. -/
structure Grid.WF (g : Grid) : Prop where
  rows_pos : 0 < g.rows
  cols_pos : 0 < g.cols
  length : g.cells.length = g.rows
  row_length : ∀ row ∈ g.cells, row.length = g.cols
  row_lt : g.cursorRow < g.rows
  col_lt : g.cursorCol < g.cols
  margin_le : g.topMargin ≤ g.bottomMargin
  bottom_lt : g.bottomMargin < g.rows

namespace Grid

/-- No cell of the grid is either half of a wide character. -/
def Narrow (g : Grid) : Prop := ∀ row ∈ g.cells, ∀ x ∈ row, x.width = .narrow

theorem breakWide_of_narrow {g : Grid} (hn : g.Narrow) (row col : Nat) : g.breakWide row col = g := by
  unfold breakWide
  rw [mapRowsWhere_of_id _ (fun r hr => breakWideRow_of_narrow (hn r hr) col _)]

theorem clearRow_of_narrow {g : Grid} (hn : g.Narrow) (row b e : Nat) :
    g.clearRow row b e = g.clearRowPlain row b e := by
  dsimp only [clearRow]
  split
  · rw [breakWide_of_narrow hn, breakWide_of_narrow hn]
  · rfl

theorem deleteChars_of_narrow {g : Grid} (hn : g.Narrow) (n : Nat) : g.deleteChars n = g.deleteCharsPlain n := by
  dsimp only [deleteChars]
  split
  · rfl
  · rw [breakWide_of_narrow hn, breakWide_of_narrow hn]

theorem insertChars_of_narrow {g : Grid} (hn : g.Narrow) (n : Nat) : g.insertChars n = g.insertCharsPlain n := by
  dsimp only [insertChars]
  split
  · rfl
  · simp only [breakWide_of_narrow hn]
    split <;> rfl

theorem init_wf (rows cols : Int) : (init rows cols).WF where
  rows_pos := atLeastOne_pos rows
  cols_pos := atLeastOne_pos cols
  length := by simp [init]
  row_length := by
    intro row h
    simp [init, blankRow] at h ⊢
    rw [h.2]
    simp
  row_lt := atLeastOne_pos rows
  col_lt := atLeastOne_pos cols
  margin_le := Nat.zero_le _
  bottom_lt := by have := atLeastOne_pos rows; simp [init]; omega

theorem breakWide_wf {g : Grid} (h : g.WF) (row col : Nat) : (g.breakWide row col).WF :=
  { h with
    length := by simp [breakWide, length_mapRowsWhere, h.length]
    row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by rw [length_breakWideRow, hr]) }

theorem clearRowPlain_wf {g : Grid} (h : g.WF) (row b e : Nat) : (g.clearRowPlain row b e).WF where
  rows_pos := h.rows_pos
  cols_pos := h.cols_pos
  length := by simp [clearRowPlain, length_mapRowsWhere, h.length]
  row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by rw [length_clearRange, hr])
  row_lt := h.row_lt
  col_lt := h.col_lt
  margin_le := h.margin_le
  bottom_lt := h.bottom_lt

theorem clearRow_wf {g : Grid} (h : g.WF) (row b e : Nat) : (g.clearRow row b e).WF := by
  dsimp only [clearRow]
  split
  · exact clearRowPlain_wf (breakWide_wf (breakWide_wf h _ _) _ _) _ _ _
  · exact clearRowPlain_wf h _ _ _

theorem clearRowsWhere_wf {g : Grid} (h : g.WF) (p : Nat → Bool) : (g.clearRowsWhere p).WF where
  rows_pos := h.rows_pos
  cols_pos := h.cols_pos
  length := by simp [clearRowsWhere, length_mapRowsWhere, h.length]
  row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by rw [length_clearRange, hr])
  row_lt := h.row_lt
  col_lt := h.col_lt
  margin_le := h.margin_le
  bottom_lt := h.bottom_lt

theorem blankRows_mem {g : Grid} {row : List Cell} (hrow : row ∈ g.blankRows k) : row.length = g.cols := by
  simp only [blankRows, List.mem_replicate] at hrow
  rw [hrow.2]
  simp [blankRow]

theorem shiftUp_wf {g : Grid} (h : g.WF) (top n : Nat) : (g.shiftUp top n).WF :=
  { h with
    length := by
      have := h.length
      have := h.bottom_lt
      simp only [shiftUp, length_insertAt, length_eraseRange, blankRows, List.length_replicate, regionCount]
      omega
    row_length := by
      intro row hrow
      rcases mem_insertAt hrow with hrow | hrow
      · exact h.row_length _ (mem_eraseRange hrow)
      · exact blankRows_mem hrow }

theorem shiftDown_wf {g : Grid} (h : g.WF) (top n : Nat) : (g.shiftDown top n).WF :=
  { h with
    length := by
      have := h.length
      have := h.bottom_lt
      simp only [shiftDown, length_insertAt, length_eraseRange, blankRows, List.length_replicate, regionCount]
      omega
    row_length := by
      intro row hrow
      rcases mem_insertAt hrow with hrow | hrow
      · exact h.row_length _ (mem_eraseRange hrow)
      · exact blankRows_mem hrow }

theorem lineFeed_wf {g : Grid} (h : g.WF) : g.lineFeed.WF := by
  dsimp only [lineFeed]
  split
  · exact shiftUp_wf (g := { g with pendingWrap := false }) { h with } _ _
  · split
    · rename_i hlt
      exact { h with row_lt := by simp at hlt ⊢; omega }
    · exact { h with }

theorem reverseIndex_wf {g : Grid} (h : g.WF) : g.reverseIndex.WF := by
  dsimp only [reverseIndex]
  split
  · exact shiftDown_wf (g := { g with pendingWrap := false }) { h with } _ _
  · split
    · have := h.row_lt
      exact { h with row_lt := by simp; omega }
    · exact { h with }

theorem takeWrap_wf {g : Grid} (h : g.WF) : g.takeWrap.WF := by
  unfold takeWrap
  split
  · exact lineFeed_wf { h with col_lt := h.cols_pos }
  · exact h

theorem writeCell_wf {g : Grid} (h : g.WF) (col : Nat) (x : Cell) : (g.writeCell col x).WF :=
  { h with
    length := by simp [writeCell, length_mapRowsWhere, h.length]
    row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by simp [hr]) }

theorem lineFeed_cursorCol (g : Grid) : g.lineFeed.cursorCol = g.cursorCol ∧ g.lineFeed.cols = g.cols := by
  dsimp only [lineFeed]
  split
  · exact ⟨rfl, rfl⟩
  · split <;> exact ⟨rfl, rfl⟩

theorem wrapFor_wf {g : Grid} (h : g.WF) (span : Nat) : (g.wrapFor span).WF := by
  unfold wrapFor
  split
  · exact lineFeed_wf { h with col_lt := h.cols_pos }
  · exact h

/-- After `wrapFor`, a character that fits on a row at all fits from the cursor. -/
theorem wrapFor_fits {g : Grid} {span : Nat} (hs : span ≤ g.cols) :
    (g.wrapFor span).cursorCol + span ≤ (g.wrapFor span).cols := by
  unfold wrapFor
  split
  · obtain ⟨hc, hl⟩ := lineFeed_cursorCol { g with cursorCol := 0 }
    rw [hc, hl]
    simpa using hs
  · omega

theorem writeChar_wf {g : Grid} (h : g.WF) (c : Char) (wide : Bool) : (g.writeChar c wide).WF := by
  unfold writeChar
  split
  · exact writeCell_wf (writeCell_wf (breakWide_wf (breakWide_wf h _ _) _ _) _ _) _ _
  · exact writeCell_wf (breakWide_wf h _ _) _ _

theorem writeChar_cursor (g : Grid) (c : Char) (wide : Bool) :
    (g.writeChar c wide).cursorCol = g.cursorCol ∧ (g.writeChar c wide).cols = g.cols := by
  unfold writeChar
  split <;> exact ⟨rfl, rfl⟩

theorem advanceBy_wf {g : Grid} (h : g.WF) {span : Nat} (hfit : g.cursorCol + span ≤ g.cols) :
    (g.advanceBy span).WF := by
  unfold advanceBy
  split
  · have := h.cols_pos
    exact { h with col_lt := by simp; omega }
  · rename_i hne
    exact { h with col_lt := by simp at hne ⊢; omega }

theorem spanOf_le {g : Grid} (h : g.WF) (w : Nat) : g.spanOf w ≤ g.cols := by
  have := h.cols_pos
  unfold spanOf isWide
  split
  · rename_i hw
    simp only [Bool.and_eq_true, decide_eq_true_eq] at hw
    exact hw.2
  · omega

theorem putChar_wf {g : Grid} (h : g.WF) (c : Char) (w : Nat) : (g.putChar c w).WF := by
  unfold putChar
  have h1 := takeWrap_wf h
  have h2 := wrapFor_wf h1 (g.takeWrap.spanOf w)
  have hfit := wrapFor_fits (spanOf_le h1 w)
  obtain ⟨hc, hl⟩ := writeChar_cursor (g.takeWrap.wrapFor (g.takeWrap.spanOf w)) c (g.takeWrap.isWide w)
  exact advanceBy_wf (writeChar_wf h2 _ _) (by rw [hc, hl]; exact hfit)

theorem combineChar_wf {g : Grid} (h : g.WF) (m : Char) : (g.combineChar m).WF := by
  unfold combineChar
  split
  · exact { h with
      length := by simp [length_mapRowsWhere, h.length]
      row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by rw [length_updateAt, hr]) }
  · exact h

theorem carriageReturn_wf {g : Grid} (h : g.WF) : g.carriageReturn.WF :=
  { h with col_lt := h.cols_pos }

theorem backspace_wf {g : Grid} (h : g.WF) : g.backspace.WF :=
  { h with col_lt := by have := h.col_lt; simp [backspace]; omega }

theorem moveCursor_wf {g : Grid} (h : g.WF) (row col : Int) : (g.moveCursor row col).WF :=
  { h with
    row_lt := clampTo_lt row h.rows_pos
    col_lt := clampTo_lt col h.cols_pos }

theorem eraseInLine_wf {g : Grid} (h : g.WF) (mode : EraseMode) : (g.eraseInLine mode).WF := by
  cases mode <;> first | exact clearRow_wf h _ _ _ | exact h

theorem eraseInDisplay_wf {g : Grid} (h : g.WF) (mode : EraseMode) : (g.eraseInDisplay mode).WF := by
  cases mode
  · exact clearRowsWhere_wf (eraseInLine_wf h .toEnd) _
  · exact eraseInLine_wf (clearRowsWhere_wf h _) .toStart
  · exact clearRowsWhere_wf h _
  · exact clearRowsWhere_wf h _
  · exact h

theorem deleteCount_le {g : Grid} (h : g.WF) (n : Nat) : g.cursorCol + g.deleteCount n ≤ g.cols := by
  have := h.col_lt
  simp [deleteCount]
  omega

theorem deleteCharsPlain_wf {g : Grid} (h : g.WF) (n : Nat) : (g.deleteCharsPlain n).WF :=
  { h with
    length := by simp [deleteCharsPlain, length_mapRowsWhere, h.length]
    row_length := rows_mapRowsWhere _ _ h.row_length (fun row hr => by
      rw [length_deleteRow _ _ _ _ (by rw [hr]; exact deleteCount_le h n), hr]) }

theorem deleteChars_wf {g : Grid} (h : g.WF) (n : Nat) : (g.deleteChars n).WF := by
  dsimp only [deleteChars]
  split
  · exact deleteCharsPlain_wf h n
  · exact deleteCharsPlain_wf (breakWide_wf (breakWide_wf h _ _) _ _) n

theorem insertRow_length (row : List Cell) (at_ count cols : Nat) (blank : Cell) :
    (insertRow row at_ count cols blank).length = cols :=
  length_resizeList _ _ _

theorem insertCharsPlain_wf {g : Grid} (h : g.WF) (n : Nat) : (g.insertCharsPlain n).WF :=
  { h with
    length := by simp [insertCharsPlain, length_mapRowsWhere, h.length]
    row_length := rows_mapRowsWhere _ _ h.row_length (fun _ _ => insertRow_length _ _ _ _ _) }

theorem insertChars_wf {g : Grid} (h : g.WF) (n : Nat) : (g.insertChars n).WF := by
  dsimp only [insertChars]
  split
  · exact insertCharsPlain_wf h n
  · split
    · exact insertCharsPlain_wf (breakWide_wf (breakWide_wf h _ _) _ _) n
    · exact insertCharsPlain_wf (breakWide_wf h _ _) n

theorem eraseChars_wf {g : Grid} (h : g.WF) (n : Nat) : (g.eraseChars n).WF :=
  clearRow_wf h _ _ _

theorem setScrollRegion_wf {g : Grid} (h : g.WF) (top bottom : Int) : (g.setScrollRegion top bottom).WF := by
  dsimp only [setScrollRegion]
  split
  · rename_i hlt
    exact { h with
      row_lt := h.rows_pos
      col_lt := h.cols_pos
      margin_le := Nat.le_of_lt hlt
      bottom_lt := clampTo_lt bottom h.rows_pos }
  · exact h

theorem insertRows_wf {g : Grid} (h : g.WF) (n : Nat) : (g.insertRows n).WF := by
  unfold insertRows
  split
  · exact { shiftDown_wf h _ n with col_lt := h.cols_pos }
  · exact h

theorem deleteRows_wf {g : Grid} (h : g.WF) (n : Nat) : (g.deleteRows n).WF := by
  unfold deleteRows
  split
  · exact { shiftUp_wf h _ n with col_lt := h.cols_pos }
  · exact h

theorem scrollRegionUp_wf {g : Grid} (h : g.WF) (n : Nat) : (g.scrollRegionUp n).WF := shiftUp_wf h _ n

theorem scrollRegionDown_wf {g : Grid} (h : g.WF) (n : Nat) : (g.scrollRegionDown n).WF := shiftDown_wf h _ n

theorem resize_wf (g : Grid) (rows cols : Int) : (g.resize rows cols).WF where
  rows_pos := atLeastOne_pos rows
  cols_pos := atLeastOne_pos cols
  length := by simp [resize, length_resizeList]
  row_length := by
    intro row hrow
    simp only [resize, List.mem_map] at hrow
    obtain ⟨r, _, rfl⟩ := hrow
    rw [length_dropCutWide]
    exact length_resizeList _ _ _
  row_lt := by have := atLeastOne_pos rows; simp [resize]; omega
  col_lt := by have := atLeastOne_pos cols; simp [resize]; omega
  margin_le := Nat.zero_le _
  bottom_lt := by have := atLeastOne_pos rows; simp [resize]; omega

theorem setPen_wf {g : Grid} (h : g.WF) (s : Style) : (g.setPen s).WF := { h with }

theorem step_wf {g : Grid} (h : g.WF) (op : Op) : (g.step op).WF := by
  cases op with
  | put c w => exact putChar_wf h c w
  | comb m => exact combineChar_wf h m
  | lf => exact lineFeed_wf h
  | ri => exact reverseIndex_wf h
  | cr => exact carriageReturn_wf h
  | bs => exact backspace_wf h
  | move r c => exact moveCursor_wf h r c
  | el m => exact eraseInLine_wf h m
  | ed m => exact eraseInDisplay_wf h m
  | dch n => exact deleteChars_wf h n
  | resize r c => exact resize_wf g r c
  | pen s => exact setPen_wf h s
  | ich n => exact insertChars_wf h n
  | ech n => exact eraseChars_wf h n
  | region t b => exact setScrollRegion_wf h t b
  | il n => exact insertRows_wf h n
  | dl n => exact deleteRows_wf h n
  | su n => exact scrollRegionUp_wf h n
  | sd n => exact scrollRegionDown_wf h n

theorem run_wf {g : Grid} (h : g.WF) (ops : List Op) : (g.run ops).WF := by
  induction ops generalizing g with
  | nil => exact h
  | cons op ops ih => exact ih (step_wf h op)

/-- Any sequence of operations, starting from the constructor, leaves a well-formed grid. -/
theorem init_run_wf (rows cols : Int) (ops : List Op) : ((init rows cols).run ops).WF :=
  run_wf (init_wf rows cols) ops

/-! ## What each operation does to the cells -/

/-- The cell at row `r`, column `c`, or `none` off the grid. -/
def cell (g : Grid) (r c : Nat) : Option Cell := g.cells[r]?.bind (·[c]?)

theorem cell_of_ge {g : Grid} (h : g.WF) (r : Nat) {c : Nat} (hc : g.cols ≤ c) : g.cell r c = none := by
  unfold cell
  cases hrow : g.cells[r]? with
  | none => rfl
  | some row =>
    have := h.row_length row (List.mem_of_getElem? hrow)
    simp
    omega

theorem clearRow_cell {g : Grid} (hn : g.Narrow) (row b e r c : Nat) :
    (g.clearRow row b e).cell r c =
      if r = row ∧ b ≤ c ∧ c < min e g.cols then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  rw [clearRow_of_narrow hn]
  unfold cell clearRowPlain
  simp only [getElem?_mapRowsWhere]
  cases g.cells[r]? with
  | none => simp
  | some row' =>
    by_cases hr : r = row <;> simp [hr, getElem?_clearRange] <;> split <;> simp_all

theorem clearRowsWhere_cell (g : Grid) (p : Nat → Bool) (r c : Nat) :
    (g.clearRowsWhere p).cell r c =
      if p r ∧ c < g.cols then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  unfold cell clearRowsWhere
  simp only [getElem?_mapRowsWhere]
  cases g.cells[r]? with
  | none => simp
  | some row' =>
    by_cases hp : p r <;> simp [hp, getElem?_clearRange]

/-- Off the grid both sides are `none`, so a condition `c < g.cols` can be dropped. -/
theorem map_blank_of_wf {g : Grid} (h : g.WF) (r c : Nat) (P : Prop) [Decidable P] :
    (if P ∧ c < g.cols then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c) =
      (if P then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c) := by
  by_cases hc : c < g.cols
  · simp [hc]
  · rw [cell_of_ge h r (by omega)]
    simp

/-- `EL 0`: blanks the cursor's row from the cursor to the end, and nothing else. -/
theorem eraseInLine_toEnd {g : Grid} (h : g.WF) (hn : g.Narrow) (r c : Nat) :
    (g.eraseInLine .toEnd).cell r c =
      if r = g.cursorRow ∧ g.cursorCol ≤ c then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  simp only [eraseInLine, clearRow_cell hn, Nat.min_self]
  rw [← map_blank_of_wf h r c (r = g.cursorRow ∧ g.cursorCol ≤ c)]
  simp [and_assoc]

/-- `EL 1`: blanks the cursor's row from the start up to and including the cursor, and nothing else. -/
theorem eraseInLine_toStart {g : Grid} (h : g.WF) (hn : g.Narrow) (r c : Nat) :
    (g.eraseInLine .toStart).cell r c =
      if r = g.cursorRow ∧ c ≤ g.cursorCol then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  simp only [eraseInLine, clearRow_cell hn]
  rw [Nat.min_eq_left h.col_lt]
  by_cases hr : r = g.cursorRow <;> simp [hr, Nat.lt_succ_iff]

/-- `EL 2`: blanks the cursor's whole row, and nothing else. -/
theorem eraseInLine_all {g : Grid} (h : g.WF) (hn : g.Narrow) (r c : Nat) :
    (g.eraseInLine .all).cell r c =
      if r = g.cursorRow then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  simp only [eraseInLine, clearRow_cell hn, Nat.min_self]
  rw [← map_blank_of_wf h r c (r = g.cursorRow)]
  simp

/-- `EL` with any other parameter changes nothing. -/
theorem eraseInLine_other (g : Grid) : g.eraseInLine .other = g := rfl

/-- `ED 2`: every cell on the grid is blank. -/
theorem eraseInDisplay_all {g : Grid} (h : g.WF) (r c : Nat) :
    (g.eraseInDisplay .all).cell r c = (g.cell r c).map (fun _ => g.blankCell) := by
  simp only [eraseInDisplay, clearRowsWhere_cell]
  rw [map_blank_of_wf h r c True]
  simp

/-- `DCH n`: rows other than the cursor's are unchanged. -/
theorem deleteChars_other_row {g : Grid} (hn : g.Narrow) (n : Nat) {r : Nat} (hr : r ≠ g.cursorRow) :
    (g.deleteChars n).cells[r]? = g.cells[r]? := by
  rw [deleteChars_of_narrow hn]
  simp [deleteCharsPlain, getElem?_mapRowsWhere, hr]

/-- `DCH n`: the cursor's row loses `deleteCount n` cells at the cursor and gains as many blanks at the end. -/
theorem deleteChars_cursor_row {g : Grid} (hn : g.Narrow) (n : Nat) :
    (g.deleteChars n).cells[g.cursorRow]? =
      g.cells[g.cursorRow]?.map (fun row =>
        row.take g.cursorCol ++ row.drop (g.cursorCol + g.deleteCount n) ++ blankRow (g.deleteCount n) g.blankCell) := by
  rw [deleteChars_of_narrow hn]
  simp [deleteCharsPlain, getElem?_mapRowsWhere, deleteRow]

/-- `DCH n` removes `std::min(n, num_cols - cursor_col)` cells. -/
theorem deleteCount_eq (g : Grid) (n : Nat) : g.deleteCount n = min n (g.cols - g.cursorCol) := rfl

/-- `DCH n`: the cursor's row keeps its length. -/
theorem deleteChars_row_length {g : Grid} (h : g.WF) (n : Nat) :
    ∀ row ∈ (g.deleteChars n).cells, row.length = g.cols := by
  have hc : (g.deleteChars n).cols = g.cols := by
    dsimp only [deleteChars]
    split <;> rfl
  rw [← hc]
  exact (deleteChars_wf h n).row_length

/-- `DCH n`: cells left of the cursor are unchanged. -/
theorem deleteChars_prefix {g : Grid} (h : g.WF) (hn : g.Narrow) (n : Nat) {c : Nat} (hc : c < g.cursorCol) :
    (g.deleteChars n).cell g.cursorRow c = g.cell g.cursorRow c := by
  unfold cell
  rw [deleteChars_cursor_row hn]
  cases hrow : g.cells[g.cursorRow]? with
  | none => rfl
  | some row =>
    have hl := h.row_length row (List.mem_of_getElem? hrow)
    have := h.col_lt
    simp only [Option.map_some, Option.bind_some]
    rw [List.append_assoc, List.getElem?_append_left (by simp; omega), List.getElem?_take_of_lt hc]

/-- `moveCursor` puts the cursor at the clamped target (see `clampTo_of_lt`, `clampTo_of_neg`,
`clampTo_of_ge`) and leaves the cells alone. -/
theorem moveCursor_spec (g : Grid) (row col : Int) :
    (g.moveCursor row col).cursorRow = clampTo row g.rows ∧
      (g.moveCursor row col).cursorCol = clampTo col g.cols ∧
      (g.moveCursor row col).cells = g.cells :=
  ⟨rfl, rfl, rfl⟩

theorem advanceBy_cells (g : Grid) (span : Nat) : (g.advanceBy span).cells = g.cells := by
  unfold advanceBy
  split <;> rfl

theorem takeWrap_of_not_pending {g : Grid} (hw : g.pendingWrap = false) : g.takeWrap = g := by
  simp [takeWrap, hw]

theorem writeCell_cell {g : Grid} (h : g.WF) {col : Nat} (hc : col < g.cols) (x : Cell) :
    (g.writeCell col x).cell g.cursorRow col = some x := by
  have hrow_lt : g.cursorRow < g.cells.length := by rw [h.length]; exact h.row_lt
  have hl := h.row_length _ (List.getElem_mem hrow_lt)
  unfold cell
  simp only [writeCell, getElem?_mapRowsWhere, List.getElem?_eq_getElem hrow_lt, Option.map_some,
    beq_self_eq_true, ite_true, Option.bind_some]
  exact List.getElem?_set_self (by rw [hl]; exact hc)

/-- `putChar` of a narrow character without a pending wrap writes it under the cursor. -/
theorem putChar_writes {g : Grid} (h : g.WF) (hw : g.pendingWrap = false) (ch : Char) :
    (g.putChar ch 1).cell g.cursorRow g.cursorCol = some { keycode := ch, style := g.pen } := by
  have hb := breakWide_wf h g.cursorRow g.cursorCol
  have hnw : g.isWide 1 = false := by simp [isWide, wideColumns]
  have hs : g.spanOf 1 = 1 := by simp [spanOf, hnw]
  have hf : g.wrapFor 1 = g := by
    have := h.col_lt
    simp only [wrapFor]
    split <;> first | rfl | omega
  unfold putChar
  rw [takeWrap_of_not_pending hw]
  simp only [hs, hnw, hf]
  unfold cell
  rw [advanceBy_cells]
  have := writeCell_cell hb (col := g.cursorCol) h.col_lt { keycode := ch, style := g.pen }
  unfold cell at this
  simp only [writeChar, Bool.false_eq_true, ↓reduceIte]
  exact this

/-- Background color erase: an erased cell is empty, keeps the pen's background, and nothing else. -/
theorem blankCell_spec (g : Grid) :
    g.blankCell.keycode = '\x00' ∧ g.blankCell.style = { background := g.pen.background } :=
  ⟨rfl, rfl⟩

/-- `setPen` changes only the pen: the cells, the cursor and the size stay the same. -/
theorem setPen_spec (g : Grid) (s : Style) :
    (g.setPen s).pen = s ∧ (g.setPen s).cells = g.cells ∧ (g.setPen s).cursorRow = g.cursorRow ∧
      (g.setPen s).cursorCol = g.cursorCol :=
  ⟨rfl, rfl, rfl, rfl⟩

/-! ## Scroll regions -/

/-- `shiftUp top n` moves the rows of `[top, bottomMargin]` up by `k = regionCount top n` and fills the
last `k` rows of the region with blanks. Rows outside `[top, bottomMargin]` do not change. -/
theorem shiftUp_cells {g : Grid} (h : g.WF) {top : Nat} (ht : top ≤ g.bottomMargin) (n r : Nat) :
    (g.shiftUp top n).cells[r]? =
      if r < top ∨ g.bottomMargin < r then g.cells[r]?
      else if r + g.regionCount top n ≤ g.bottomMargin then g.cells[r + g.regionCount top n]?
      else some (blankRow g.cols g.blankCell) := by
  have hl := h.length
  have hb := h.bottom_lt
  have hk : g.regionCount top n ≤ g.bottomMargin + 1 - top := Nat.min_le_right _ _
  have he : top + g.regionCount top n ≤ g.cells.length := by omega
  simp only [shiftUp]
  rw [getElem?_insertAt _ _ (by rw [length_eraseRange]; omega)]
  simp only [blankRows, List.length_replicate, List.getElem?_replicate, getElem?_eraseRange _ he]
  generalize g.regionCount top n = k at *
  repeat' split
  all_goals first | rfl | omega | (congr 1; omega)

/-- `shiftDown top n` moves the rows of `[top, bottomMargin]` down by `k = regionCount top n` and fills
the first `k` rows from `top` with blanks. Rows outside `[top, bottomMargin]` do not change. -/
theorem shiftDown_cells {g : Grid} (h : g.WF) {top : Nat} (ht : top ≤ g.bottomMargin) (n r : Nat) :
    (g.shiftDown top n).cells[r]? =
      if r < top ∨ g.bottomMargin < r then g.cells[r]?
      else if r < top + g.regionCount top n then some (blankRow g.cols g.blankCell)
      else g.cells[r - g.regionCount top n]? := by
  have hl := h.length
  have hb := h.bottom_lt
  have hk : g.regionCount top n ≤ g.bottomMargin + 1 - top := Nat.min_le_right _ _
  have he : g.bottomMargin + 1 - g.regionCount top n + g.regionCount top n ≤ g.cells.length := by omega
  simp only [shiftDown]
  rw [getElem?_insertAt _ _ (by rw [length_eraseRange]; omega)]
  simp only [blankRows, List.length_replicate, List.getElem?_replicate, getElem?_eraseRange _ he]
  generalize g.regionCount top n = k at *
  repeat' split
  all_goals first | rfl | omega | (congr 1; omega)

theorem regionCount_one {g : Grid} {top : Nat} (ht : top ≤ g.bottomMargin) : g.regionCount top 1 = 1 := by
  simp [regionCount]
  omega

/-- A line feed on the bottom margin scrolls only the region: each row of it takes the row below,
the last row of the region is blank, and the rows outside the margins do not change. -/
theorem lineFeed_at_bottom {g : Grid} (h : g.WF) (hr : g.cursorRow = g.bottomMargin) (r : Nat) :
    g.lineFeed.cells[r]? =
      if r < g.topMargin ∨ g.bottomMargin < r then g.cells[r]?
      else if r < g.bottomMargin then g.cells[r + 1]?
      else some (blankRow g.cols g.blankCell) := by
  have hs := shiftUp_cells (g := { g with pendingWrap := false }) { h with } h.margin_le 1 r
  simp only [regionCount_one (g := { g with pendingWrap := false }) h.margin_le] at hs
  have hc : (g.cursorRow == g.bottomMargin) = true := by simp [hr]
  simp only [lineFeed, hc, ↓reduceIte]
  rw [hs]
  by_cases ho : r < g.topMargin ∨ g.bottomMargin < r
  · simp only [ho, ↓reduceIte]
  · by_cases hb : r < g.bottomMargin
    · simp only [ho, hb, ↓reduceIte, show r + 1 ≤ g.bottomMargin by omega]
      try rfl
    · simp only [ho, hb, ↓reduceIte, show ¬ r + 1 ≤ g.bottomMargin by omega]
      try rfl

/-- A line feed anywhere but the bottom margin leaves the cells alone. -/
theorem lineFeed_not_bottom (g : Grid) (hr : g.cursorRow ≠ g.bottomMargin) : g.lineFeed.cells = g.cells := by
  simp only [lineFeed, beq_iff_eq, hr, ↓reduceIte]
  split <;> rfl

/-- `ESC M` on the top margin scrolls only the region down: its first row is blank, each other
row of it takes the row above, and the rows outside the margins do not change. -/
theorem reverseIndex_at_top {g : Grid} (h : g.WF) (hr : g.cursorRow = g.topMargin) (r : Nat) :
    g.reverseIndex.cells[r]? =
      if r < g.topMargin ∨ g.bottomMargin < r then g.cells[r]?
      else if r = g.topMargin then some (blankRow g.cols g.blankCell)
      else g.cells[r - 1]? := by
  have hs := shiftDown_cells (g := { g with pendingWrap := false }) { h with } h.margin_le 1 r
  simp only [regionCount_one (g := { g with pendingWrap := false }) h.margin_le] at hs
  have hc : (g.cursorRow == g.topMargin) = true := by simp [hr]
  simp only [reverseIndex, hc, ↓reduceIte]
  rw [hs]
  by_cases ho : r < g.topMargin ∨ g.bottomMargin < r
  · simp only [ho, ↓reduceIte]
  · by_cases ht : r = g.topMargin
    · simp only [ht, ↓reduceIte, show g.topMargin < g.topMargin + 1 by omega]
      try rfl
    · simp only [ho, ht, ↓reduceIte, show ¬ r < g.topMargin + 1 by omega]
      try rfl

/-- `ESC M` anywhere but the top margin moves the cursor up one (not past row 0) and leaves the cells alone. -/
theorem reverseIndex_not_top (g : Grid) (hr : g.cursorRow ≠ g.topMargin) :
    g.reverseIndex.cells = g.cells ∧ g.reverseIndex.cursorRow = g.cursorRow - 1 := by
  simp only [reverseIndex, beq_iff_eq, hr, ↓reduceIte]
  split
  · exact ⟨rfl, rfl⟩
  · rename_i h0
    exact ⟨rfl, by simp; omega⟩

/-- `DECSTBM` with at least two rows sets the margins and homes the cursor; otherwise it changes nothing. -/
theorem setScrollRegion_spec (g : Grid) (top bottom : Int) :
    (clampTo top g.rows < clampTo bottom g.rows →
      (g.setScrollRegion top bottom).topMargin = clampTo top g.rows ∧
      (g.setScrollRegion top bottom).bottomMargin = clampTo bottom g.rows ∧
      (g.setScrollRegion top bottom).cursorRow = 0 ∧ (g.setScrollRegion top bottom).cursorCol = 0 ∧
      (g.setScrollRegion top bottom).cells = g.cells) ∧
    (¬ clampTo top g.rows < clampTo bottom g.rows → g.setScrollRegion top bottom = g) := by
  constructor
  · intro hlt
    simp [setScrollRegion, hlt]
  · intro hge
    simp only [setScrollRegion, hge, ↓reduceIte]

/-- `IL n` with the cursor in the region is `shiftDown` from the cursor row (see `shiftDown_cells`),
and the cursor goes to column 0. -/
theorem insertRows_in_region (g : Grid) (n : Nat) (hin : g.inRegion = true) :
    (g.insertRows n).cells = (g.shiftDown g.cursorRow n).cells ∧ (g.insertRows n).cursorCol = 0 := by
  simp [insertRows, hin]

/-- `DL n` with the cursor in the region is `shiftUp` from the cursor row (see `shiftUp_cells`),
and the cursor goes to column 0. -/
theorem deleteRows_in_region (g : Grid) (n : Nat) (hin : g.inRegion = true) :
    (g.deleteRows n).cells = (g.shiftUp g.cursorRow n).cells ∧ (g.deleteRows n).cursorCol = 0 := by
  simp [deleteRows, hin]

/-- `IL n` never changes a row outside the margins. -/
theorem insertRows_outside {g : Grid} (h : g.WF) (n : Nat) {r : Nat}
    (hr : r < g.topMargin ∨ g.bottomMargin < r) : (g.insertRows n).cells[r]? = g.cells[r]? := by
  unfold insertRows
  split
  · rename_i hin
    simp only [inRegion, Bool.and_eq_true, decide_eq_true_eq] at hin
    show (g.shiftDown g.cursorRow n).cells[r]? = _
    rw [shiftDown_cells h hin.2]
    simp only [show r < g.cursorRow ∨ g.bottomMargin < r by omega, ↓reduceIte]
  · rfl

/-- `DL n` never changes a row outside the margins. -/
theorem deleteRows_outside {g : Grid} (h : g.WF) (n : Nat) {r : Nat}
    (hr : r < g.topMargin ∨ g.bottomMargin < r) : (g.deleteRows n).cells[r]? = g.cells[r]? := by
  unfold deleteRows
  split
  · rename_i hin
    simp only [inRegion, Bool.and_eq_true, decide_eq_true_eq] at hin
    show (g.shiftUp g.cursorRow n).cells[r]? = _
    rw [shiftUp_cells h hin.2]
    simp only [show r < g.cursorRow ∨ g.bottomMargin < r by omega, ↓reduceIte]
  · rfl

/-- `SU n` and `SD n` never change a row outside the margins. -/
theorem scrollRegion_outside {g : Grid} (h : g.WF) (n : Nat) {r : Nat}
    (hr : r < g.topMargin ∨ g.bottomMargin < r) :
    (g.scrollRegionUp n).cells[r]? = g.cells[r]? ∧ (g.scrollRegionDown n).cells[r]? = g.cells[r]? := by
  constructor
  · simp only [scrollRegionUp, shiftUp_cells h h.margin_le, hr, ↓reduceIte]
  · simp only [scrollRegionDown, shiftDown_cells h h.margin_le, hr, ↓reduceIte]

/-! ## Inserting and erasing characters -/

/-- `ECH n`: blanks the `deleteCount n` cells from the cursor, and nothing else. -/
theorem eraseChars_cell {g : Grid} (h : g.WF) (hn : g.Narrow) (n r c : Nat) :
    (g.eraseChars n).cell r c =
      if r = g.cursorRow ∧ g.cursorCol ≤ c ∧ c < g.cursorCol + g.deleteCount n then
        (g.cell r c).map (fun _ => g.blankCell)
      else g.cell r c := by
  unfold eraseChars
  rw [clearRow_cell hn, Nat.min_eq_left (deleteCount_le h n)]

theorem resizeList_of_le {α : Type} {l : List α} {n : Nat} (d : α) (h : n ≤ l.length) :
    resizeList l n d = l.take n := by
  simp [resizeList, show n - l.length = 0 by omega]

/-- `ICH n` on the cursor's row: cells left of the cursor stay, `k = deleteCount n` blanks follow,
then the old cells from the cursor on, cut off at the right edge. -/
theorem insertChars_cursor_row {g : Grid} (h : g.WF) (hn : g.Narrow) (n c : Nat) :
    (g.insertChars n).cell g.cursorRow c =
      if c < g.cursorCol then g.cell g.cursorRow c
      else if c < g.cursorCol + g.deleteCount n then some g.blankCell
      else if c < g.cols then g.cell g.cursorRow (c - g.deleteCount n)
      else none := by
  have hrow_lt : g.cursorRow < g.cells.length := by rw [h.length]; exact h.row_lt
  have hl := h.row_length _ (List.getElem_mem hrow_lt)
  have hk := deleteCount_le h n
  rw [insertChars_of_narrow hn]
  unfold cell
  simp only [insertCharsPlain, getElem?_mapRowsWhere, List.getElem?_eq_getElem hrow_lt, Option.map_some,
    beq_self_eq_true, ↓reduceIte, Option.bind_some, insertRow]
  rw [resizeList_of_le _ (by rw [length_insertAt]; simp [blankRow]; omega), List.getElem?_take,
    getElem?_insertAt _ _ (by omega)]
  simp only [blankRow, List.length_replicate, List.getElem?_replicate]
  generalize g.deleteCount n = k at *
  repeat' split
  all_goals first | rfl | omega | (congr 1; omega) | (simp_all; omega)

end Grid

end Verification
