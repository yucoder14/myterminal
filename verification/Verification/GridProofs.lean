import Verification.Grid

/-!
# Proofs about the `Grid` model

* `Grid.WF`: the grid is `rows × cols` and the cursor is on it.
  Every operation keeps it (`step_wf`), so any sequence of operations from the
  constructor does too (`init_run_wf`).
* What each operation does to the cells: `deleteChars`, `eraseInLine`,
  `eraseInDisplay .all`, `putChar`, `moveCursor`.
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

namespace Grid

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

theorem clearRow_wf {g : Grid} (h : g.WF) (row b e : Nat) : (g.clearRow row b e).WF where
  rows_pos := h.rows_pos
  cols_pos := h.cols_pos
  length := by simp [clearRow, length_mapRowsWhere, h.length]
  row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by rw [length_clearRange, hr])
  row_lt := h.row_lt
  col_lt := h.col_lt

theorem clearRowsWhere_wf {g : Grid} (h : g.WF) (p : Nat → Bool) : (g.clearRowsWhere p).WF where
  rows_pos := h.rows_pos
  cols_pos := h.cols_pos
  length := by simp [clearRowsWhere, length_mapRowsWhere, h.length]
  row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by rw [length_clearRange, hr])
  row_lt := h.row_lt
  col_lt := h.col_lt

theorem scrollUp_wf {g : Grid} (h : g.WF) : g.scrollUp.WF where
  rows_pos := h.rows_pos
  cols_pos := h.cols_pos
  length := by
    have := h.length
    have := h.rows_pos
    simp [scrollUp]
    omega
  row_length := by
    intro row hrow
    simp only [scrollUp, List.mem_append, List.mem_singleton] at hrow
    rcases hrow with hrow | rfl
    · exact h.row_length _ (List.mem_of_mem_tail hrow)
    · simp [blankRow, scrollUp]
  row_lt := h.row_lt
  col_lt := h.col_lt

theorem lineFeed_wf {g : Grid} (h : g.WF) : g.lineFeed.WF := by
  dsimp only [lineFeed]
  split
  · exact scrollUp_wf { h with }
  · rename_i hne
    have := h.row_lt
    exact { h with row_lt := by simp at hne ⊢; omega }

theorem scrollDown_wf {g : Grid} (h : g.WF) : g.scrollDown.WF where
  rows_pos := h.rows_pos
  cols_pos := h.cols_pos
  length := by
    have := h.length
    have := h.rows_pos
    simp [scrollDown]
    omega
  row_length := by
    intro row hrow
    simp only [scrollDown, List.mem_cons] at hrow
    rcases hrow with rfl | hrow
    · simp [blankRow, scrollDown]
    · exact h.row_length _ (List.dropLast_subset _ hrow)
  row_lt := h.row_lt
  col_lt := h.col_lt

theorem reverseIndex_wf {g : Grid} (h : g.WF) : g.reverseIndex.WF := by
  dsimp only [reverseIndex]
  split
  · exact scrollDown_wf { h with }
  · have := h.row_lt
    exact { h with row_lt := by simp; omega }

theorem takeWrap_wf {g : Grid} (h : g.WF) : g.takeWrap.WF := by
  unfold takeWrap
  split
  · exact lineFeed_wf { h with col_lt := h.cols_pos }
  · exact h

theorem writeAtCursor_wf {g : Grid} (h : g.WF) (c : Char) : (g.writeAtCursor c).WF :=
  { h with
    length := by simp [writeAtCursor, length_mapRowsWhere, h.length]
    row_length := rows_mapRowsWhere _ _ h.row_length (fun _ hr => by simp [hr]) }

theorem advance_wf {g : Grid} (h : g.WF) : g.advance.WF := by
  unfold advance
  split
  · exact { h with }
  · rename_i hne
    have := h.col_lt
    exact { h with col_lt := by simp at hne ⊢; omega }

theorem putChar_wf {g : Grid} (h : g.WF) (c : Char) : (g.putChar c).WF :=
  advance_wf (writeAtCursor_wf (takeWrap_wf h) c)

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

theorem deleteChars_wf {g : Grid} (h : g.WF) (n : Nat) : (g.deleteChars n).WF :=
  { h with
    length := by simp [deleteChars, length_mapRowsWhere, h.length]
    row_length := rows_mapRowsWhere _ _ h.row_length (fun row hr => by
      rw [length_deleteRow _ _ _ _ (by rw [hr]; exact deleteCount_le h n), hr]) }

theorem resize_wf (g : Grid) (rows cols : Int) : (g.resize rows cols).WF where
  rows_pos := atLeastOne_pos rows
  cols_pos := atLeastOne_pos cols
  length := by simp [resize, length_resizeList]
  row_length := by
    intro row hrow
    simp only [resize, List.mem_map] at hrow
    obtain ⟨r, _, rfl⟩ := hrow
    exact length_resizeList _ _ _
  row_lt := by have := atLeastOne_pos rows; simp [resize]; omega
  col_lt := by have := atLeastOne_pos cols; simp [resize]; omega

theorem setPen_wf {g : Grid} (h : g.WF) (s : Style) : (g.setPen s).WF := { h with }

theorem step_wf {g : Grid} (h : g.WF) (op : Op) : (g.step op).WF := by
  cases op with
  | put c => exact putChar_wf h c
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

theorem clearRow_cell (g : Grid) (row b e r c : Nat) :
    (g.clearRow row b e).cell r c =
      if r = row ∧ b ≤ c ∧ c < min e g.cols then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  unfold cell clearRow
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
theorem eraseInLine_toEnd {g : Grid} (h : g.WF) (r c : Nat) :
    (g.eraseInLine .toEnd).cell r c =
      if r = g.cursorRow ∧ g.cursorCol ≤ c then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  simp only [eraseInLine, clearRow_cell, Nat.min_self]
  rw [← map_blank_of_wf h r c (r = g.cursorRow ∧ g.cursorCol ≤ c)]
  simp [and_assoc]

/-- `EL 1`: blanks the cursor's row from the start up to and including the cursor, and nothing else. -/
theorem eraseInLine_toStart {g : Grid} (h : g.WF) (r c : Nat) :
    (g.eraseInLine .toStart).cell r c =
      if r = g.cursorRow ∧ c ≤ g.cursorCol then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  simp only [eraseInLine, clearRow_cell]
  rw [Nat.min_eq_left h.col_lt]
  by_cases hr : r = g.cursorRow <;> simp [hr, Nat.lt_succ_iff]

/-- `EL 2`: blanks the cursor's whole row, and nothing else. -/
theorem eraseInLine_all {g : Grid} (h : g.WF) (r c : Nat) :
    (g.eraseInLine .all).cell r c =
      if r = g.cursorRow then (g.cell r c).map (fun _ => g.blankCell) else g.cell r c := by
  simp only [eraseInLine, clearRow_cell, Nat.min_self]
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
theorem deleteChars_other_row (g : Grid) (n : Nat) {r : Nat} (hr : r ≠ g.cursorRow) :
    (g.deleteChars n).cells[r]? = g.cells[r]? := by
  simp [deleteChars, getElem?_mapRowsWhere, hr]

/-- `DCH n`: the cursor's row loses `deleteCount n` cells at the cursor and gains as many blanks at the end. -/
theorem deleteChars_cursor_row (g : Grid) (n : Nat) :
    (g.deleteChars n).cells[g.cursorRow]? =
      g.cells[g.cursorRow]?.map (fun row =>
        row.take g.cursorCol ++ row.drop (g.cursorCol + g.deleteCount n) ++ blankRow (g.deleteCount n) g.blankCell) := by
  simp [deleteChars, getElem?_mapRowsWhere, deleteRow]

/-- `DCH n` removes `std::min(n, num_cols - cursor_col)` cells. -/
theorem deleteCount_eq (g : Grid) (n : Nat) : g.deleteCount n = min n (g.cols - g.cursorCol) := rfl

/-- `DCH n`: the cursor's row keeps its length. -/
theorem deleteChars_row_length {g : Grid} (h : g.WF) (n : Nat) :
    ∀ row ∈ (g.deleteChars n).cells, row.length = g.cols :=
  (deleteChars_wf h n).row_length

/-- `DCH n`: cells left of the cursor are unchanged. -/
theorem deleteChars_prefix {g : Grid} (h : g.WF) (n : Nat) {c : Nat} (hc : c < g.cursorCol) :
    (g.deleteChars n).cell g.cursorRow c = g.cell g.cursorRow c := by
  unfold cell
  rw [deleteChars_cursor_row]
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

theorem advance_cells (g : Grid) : g.advance.cells = g.cells := by
  unfold advance
  split <;> rfl

theorem takeWrap_of_not_pending {g : Grid} (hw : g.pendingWrap = false) : g.takeWrap = g := by
  simp [takeWrap, hw]

/-- `putChar` without a pending wrap writes the character under the cursor. -/
theorem putChar_writes {g : Grid} (h : g.WF) (hw : g.pendingWrap = false) (ch : Char) :
    (g.putChar ch).cell g.cursorRow g.cursorCol = some { keycode := ch, style := g.pen } := by
  have hrow_lt : g.cursorRow < g.cells.length := by rw [h.length]; exact h.row_lt
  have hl := h.row_length _ (List.getElem_mem hrow_lt)
  unfold cell
  rw [putChar, advance_cells, takeWrap_of_not_pending hw]
  simp only [writeAtCursor, getElem?_mapRowsWhere, List.getElem?_eq_getElem hrow_lt, Option.map_some,
    beq_self_eq_true, ite_true, Option.bind_some]
  exact List.getElem?_set_self (by rw [hl]; exact h.col_lt)

/-- Background color erase: an erased cell is empty, keeps the pen's background, and nothing else. -/
theorem blankCell_spec (g : Grid) :
    g.blankCell.keycode = '\x00' ∧ g.blankCell.style = { background := g.pen.background } :=
  ⟨rfl, rfl⟩

/-- `setPen` changes only the pen: the cells, the cursor and the size stay the same. -/
theorem setPen_spec (g : Grid) (s : Style) :
    (g.setPen s).pen = s ∧ (g.setPen s).cells = g.cells ∧ (g.setPen s).cursorRow = g.cursorRow ∧
      (g.setPen s).cursorCol = g.cursorCol :=
  ⟨rfl, rfl, rfl, rfl⟩

/-- `ESC M` on the top row: the new top row is blank and every other row is the old row above it. -/
theorem reverseIndex_top_cells (g : Grid) (hr : g.cursorRow = 0) :
    g.reverseIndex.cells = blankRow g.cols g.blankCell :: g.cells.dropLast ∧ g.reverseIndex.cursorRow = 0 := by
  simp [reverseIndex, scrollDown, blankCell, hr]

/-- `ESC M` below the top row moves the cursor up one and leaves the cells alone. -/
theorem reverseIndex_not_top (g : Grid) (hr : g.cursorRow ≠ 0) :
    g.reverseIndex.cells = g.cells ∧ g.reverseIndex.cursorRow = g.cursorRow - 1 := by
  simp [reverseIndex, hr]

/-- `ESC M` on the top row, cell by cell: row `r + 1` holds what row `r` held, for every row that
stays on the grid. -/
theorem reverseIndex_top_shift {g : Grid} (h : g.WF) (hr : g.cursorRow = 0) {r : Nat}
    (hlt : r + 1 < g.rows) (c : Nat) : g.reverseIndex.cell (r + 1) c = g.cell r c := by
  have hl := h.length
  unfold cell
  rw [(reverseIndex_top_cells g hr).1]
  simp only [List.getElem?_cons_succ]
  rw [List.getElem?_dropLast]
  have : r < g.cells.length - 1 := by omega
  simp [this]

end Grid

end Verification
