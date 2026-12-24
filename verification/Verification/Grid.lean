/-!
# A model of `Grid`

A line-by-line model of the alternate screen in `src/widgets/terminal/core/layers/Grid.cpp`.
Each C++ method is one pure function from `Grid` to `Grid`.

The C++ code stores sizes and the cursor as `int` and clamps them; here they are `Nat`,
and the arguments that the C++ code clamps (`moveCursor`, `resize`, the constructor)
take an `Int` and clamp it the same way.
-/

namespace Verification

/-- `include/widgets/terminal/core/values/Color.h`: the default colour, a palette index or 24-bit RGB. -/
inductive Color where
  | default
  | indexed (n : Nat)
  | rgb (r g b : Nat)
  deriving DecidableEq, Repr, Inhabited

/-- `include/widgets/terminal/core/values/Style.h`: how a cell is drawn. -/
structure Style where
  foreground : Color := .default
  background : Color := .default
  bold : Bool := false
  dim : Bool := false
  italic : Bool := false
  underline : Bool := false
  inverse : Bool := false
  hidden : Bool := false
  strikethrough : Bool := false
  deriving DecidableEq, Repr, Inhabited

/-- `include/widgets/terminal/core/values/Cell.h`: a cell holds one character, or the right half of a wide one. -/
inductive CellWidth where
  | narrow
  | wide
  | spacer
  deriving DecidableEq, Repr, Inhabited

/-- `include/widgets/terminal/core/values/Cell.h`: one character cell; keycode `0` means empty. -/
structure Cell where
  keycode : Char := '\x00'
  style : Style := {}
  width : CellWidth := .narrow
  combining : List Char := []
  deriving DecidableEq, Repr, Inhabited

/-- `MAX_COMBINING_MARKS` in `include/widgets/terminal/core/values/Unicode.h`. -/
def maxCombiningMarks : Nat := 8

/-- `WIDE_COLUMNS` in `include/widgets/terminal/core/values/Unicode.h`. -/
def wideColumns : Nat := 2

def Cell.blank : Cell := {}

/-- `Screen::blankCell`: an erased cell keeps only the pen's background (background color erase). -/
def Cell.blankWith (pen : Style) : Cell := { style := { background := pen.background } }

/-- `include/widgets/terminal/core/values/EraseMode.h`, plus `other` for any parameter without a name. -/
inductive EraseMode where
  | toEnd
  | toStart
  | all
  | scrollback
  | other
  deriving DecidableEq, Repr

/-- The cast `static_cast<EraseMode>(n)` followed by the `switch`. -/
def EraseMode.ofInt : Int → EraseMode
  | 0 => .toEnd
  | 1 => .toStart
  | 2 => .all
  | 3 => .scrollback
  | _ => .other

structure Grid where
  rows : Nat
  cols : Nat
  cells : List (List Cell)
  cursorRow : Nat
  cursorCol : Nat
  pendingWrap : Bool
  pen : Style := {}
  topMargin : Nat := 0
  bottomMargin : Nat
  deriving Repr

def blankRow (n : Nat) (blank : Cell := Cell.blank) : List Cell := List.replicate n blank

/-- `std::max(1, n)` for a size passed as `int`. -/
def atLeastOne (n : Int) : Nat := (max 1 n).toNat

/-- `std::clamp(x, 0, n - 1)` for `n ≥ 1`. -/
def clampTo (x : Int) (n : Nat) : Nat := (max 0 (min x ((n : Int) - 1))).toNat

/-- Set the cells of `row` with index in `[b, e)` to `blank`. -/
def clearRange (row : List Cell) (b e : Nat) (blank : Cell) : List Cell :=
  row.mapIdx fun i c => if b ≤ i ∧ i < e then blank else c

/-- Apply `f` to the rows whose index satisfies `p`. -/
def mapRowsWhere (cells : List (List Cell)) (p : Nat → Bool) (f : List Cell → List Cell) :
    List (List Cell) :=
  cells.mapIdx fun i row => if p i then f row else row

/-- `std::vector::erase(begin + at, begin + at + k)`. -/
def eraseRange {α : Type} (l : List α) (at_ k : Nat) : List α :=
  l.take at_ ++ l.drop (at_ + k)

/-- `std::vector::insert(begin + at, xs.begin(), xs.end())`. -/
def insertAt {α : Type} (l : List α) (at_ : Nat) (xs : List α) : List α :=
  l.take at_ ++ xs ++ l.drop at_

/-- `std::vector::resize(n)` with `d` as the value of new elements. -/
def resizeList {α : Type} (l : List α) (n : Nat) (d : α) : List α :=
  l.take n ++ List.replicate (n - l.length) d

/-- The width of the cell at `i`, if there is one. -/
def widthAt (row : List Cell) (i : Nat) : Option CellWidth := row[i]?.map (·.width)

/-- `Grid::breakWide` on one row: if the cell at `col` is either half of a wide character,
both halves become `blank`. -/
def breakWideRow (row : List Cell) (col : Nat) (blank : Cell) : List Cell :=
  match widthAt row col with
  | some .spacer =>
    let row' := row.set col blank
    if 0 < col ∧ widthAt row (col - 1) = some .wide then row'.set (col - 1) blank else row'
  | some .wide =>
    let row' := row.set col blank
    if widthAt row (col + 1) = some .spacer then row'.set (col + 1) blank else row'
  | _ => row

/-- `combineChar` on one cell: the mark is appended unless the cell already holds the most marks. -/
def addMark (x : Cell) (m : Char) : Cell :=
  if x.combining.length < maxCombiningMarks then { x with combining := x.combining ++ [m] } else x

/-- `row[i] = f(row[i])`, or nothing past the end. -/
def updateAt (row : List Cell) (i : Nat) (f : Cell → Cell) : List Cell :=
  match row[i]? with
  | some x => row.set i (f x)
  | none => row

/-- The loop in `Grid::resize`: a wide character cut in half at the new right edge is cleared. -/
def dropCutWide (row : List Cell) (cols : Nat) : List Cell :=
  if widthAt row (cols - 1) = some .wide then row.set (cols - 1) Cell.blank else row

namespace Grid

/-- The constructor `Grid(int rows, int cols)`. -/
def init (rows cols : Int) : Grid :=
  let r := atLeastOne rows
  let c := atLeastOne cols
  { rows := r, cols := c, cells := List.replicate r (blankRow c),
    cursorRow := 0, cursorCol := 0, pendingWrap := false, bottomMargin := r - 1 }

/-- `Screen::blankCell` for the grid's pen. -/
def blankCell (g : Grid) : Cell := Cell.blankWith g.pen

/-- `Screen::setPen`. -/
def setPen (g : Grid) (s : Style) : Grid := { g with pen := s }

/-- `Grid::breakWide`. -/
def breakWide (g : Grid) (row col : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == row) (breakWideRow · col g.blankCell) }

/-- The loop of `Grid::clearRow`, after the wide characters at its edges are broken. -/
def clearRowPlain (g : Grid) (row b e : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == row) (clearRange · b (min e g.cols) g.blankCell) }

/-- `Grid::clearRow`: a non-empty range first breaks the wide characters at both edges. -/
def clearRow (g : Grid) (row b e : Nat) : Grid :=
  let last := min e g.cols
  (if b < last then (g.breakWide row b).breakWide row (last - 1) else g).clearRowPlain row b e

/-- `Grid::regionCount`: how many rows a shift from `top` moves, `std::min(count, bottom_margin - top + 1)`. -/
def regionCount (g : Grid) (top n : Nat) : Nat := min n (g.bottomMargin + 1 - top)

/-- `k` blank rows in the pen's background. -/
def blankRows (g : Grid) (k : Nat) : List (List Cell) := List.replicate k (blankRow g.cols g.blankCell)

/-- `Grid::shiftUp`: rows `[top, top + k)` are erased and `k` blank rows are inserted so that
the region still ends at `bottomMargin`. Rows below the region do not move. -/
def shiftUp (g : Grid) (top n : Nat) : Grid :=
  let k := g.regionCount top n
  { g with cells := insertAt (eraseRange g.cells top k) (g.bottomMargin + 1 - k) (g.blankRows k) }

/-- `Grid::shiftDown`: the last `k` rows of the region are erased and `k` blank rows are
inserted at `top`. Rows above `top` and below the region do not move. -/
def shiftDown (g : Grid) (top n : Nat) : Grid :=
  let k := g.regionCount top n
  { g with cells := insertAt (eraseRange g.cells (g.bottomMargin + 1 - k) k) top (g.blankRows k) }

/-- On the bottom margin the region scrolls up one; elsewhere the cursor moves down one,
if it is not on the last row. -/
def lineFeed (g : Grid) : Grid :=
  let g := { g with pendingWrap := false }
  if g.cursorRow == g.bottomMargin then g.shiftUp g.topMargin 1
  else if g.cursorRow < g.rows - 1 then { g with cursorRow := g.cursorRow + 1 }
  else g

/-- `ESC M`: on the top margin the region scrolls down one; elsewhere the cursor moves up one,
if it is not on row 0. -/
def reverseIndex (g : Grid) : Grid :=
  let g := { g with pendingWrap := false }
  if g.cursorRow == g.topMargin then g.shiftDown g.topMargin 1
  else if 0 < g.cursorRow then { g with cursorRow := g.cursorRow - 1 }
  else g

/-- The first step of `putChar`: a pending wrap moves to the start of the next row. -/
def takeWrap (g : Grid) : Grid :=
  if g.pendingWrap then ({ g with pendingWrap := false, cursorCol := 0 }).lineFeed else g

/-- The second step of `putChar`: a character that does not fit before the right edge wraps first. -/
def wrapFor (g : Grid) (span : Nat) : Grid :=
  if g.cols < g.cursorCol + span then ({ g with cursorCol := 0 }).lineFeed else g

/-- `cells[cursor_row][col] = cell`. -/
def writeCell (g : Grid) (col : Nat) (cell : Cell) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (·.set col cell) }

/-- The last step of `putChar`: reaching the right edge sets the pending wrap in the last column,
otherwise the cursor moves right by the character's width. -/
def advanceBy (g : Grid) (span : Nat) : Grid :=
  if g.cursorCol + span == g.cols then { g with cursorCol := g.cols - 1, pendingWrap := true }
  else { g with cursorCol := g.cursorCol + span }

/-- Whether `putChar` stores a character of width `w` as wide: only on a grid of at least two columns. -/
def isWide (g : Grid) (w : Nat) : Bool := w == wideColumns && wideColumns ≤ g.cols

def spanOf (g : Grid) (w : Nat) : Nat := if g.isWide w then wideColumns else 1

/-- The writes of `putChar` once the cursor is placed: break what the character covers, then write
the spacer (for a wide character) and the character. -/
def writeChar (g : Grid) (c : Char) (wide : Bool) : Grid :=
  let g := g.breakWide g.cursorRow g.cursorCol
  let g := if wide then
      (g.breakWide g.cursorRow (g.cursorCol + 1)).writeCell (g.cursorCol + 1) { style := g.pen, width := .spacer }
    else g
  g.writeCell g.cursorCol { keycode := c, style := g.pen, width := if wide then .wide else .narrow }

def putChar (g : Grid) (c : Char) (w : Nat) : Grid :=
  let g := g.takeWrap
  let wide := g.isWide w
  let span := g.spanOf w
  let g := g.wrapFor span
  (g.writeChar c wide).advanceBy span

/-- The cell `combineChar` adds a mark to: the one before the cursor, or the cursor's cell while
a wrap is pending; the left half when that is a spacer. -/
def markColumn (g : Grid) : Option Nat :=
  let col := if g.pendingWrap then some g.cursorCol
    else if g.cursorCol = 0 then none else some (g.cursorCol - 1)
  col.map fun c =>
    if 0 < c ∧ (g.cells[g.cursorRow]?.bind (widthAt · c)) = some .spacer then c - 1 else c

def combineChar (g : Grid) (m : Char) : Grid :=
  match g.markColumn with
  | some col => { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (updateAt · col (addMark · m)) }
  | none => g

def carriageReturn (g : Grid) : Grid :=
  { g with pendingWrap := false, cursorCol := 0 }

def backspace (g : Grid) : Grid :=
  { g with pendingWrap := false, cursorCol := g.cursorCol - 1 }

def moveCursor (g : Grid) (row col : Int) : Grid :=
  { g with pendingWrap := false, cursorRow := clampTo row g.rows, cursorCol := clampTo col g.cols }

def eraseInLine (g : Grid) : EraseMode → Grid
  | .toEnd => g.clearRow g.cursorRow g.cursorCol g.cols
  | .toStart => g.clearRow g.cursorRow 0 (g.cursorCol + 1)
  | .all => g.clearRow g.cursorRow 0 g.cols
  | _ => g

def clearRowsWhere (g : Grid) (p : Nat → Bool) : Grid :=
  { g with cells := mapRowsWhere g.cells p (clearRange · 0 g.cols g.blankCell) }

def eraseInDisplay (g : Grid) : EraseMode → Grid
  | .toEnd => (g.eraseInLine .toEnd).clearRowsWhere (fun r => g.cursorRow < r)
  | .toStart => (g.clearRowsWhere (fun r => r < g.cursorRow)).eraseInLine .toStart
  | .all => g.clearRowsWhere (fun _ => true)
  | .scrollback => g.clearRowsWhere (fun _ => true)
  | .other => g

/-- The number of cells `deleteChars n` removes: `std::min(count, num_cols - cursor_col)`. -/
def deleteCount (g : Grid) (n : Nat) : Nat := min n (g.cols - g.cursorCol)

def deleteRow (row : List Cell) (at_ count : Nat) (blank : Cell) : List Cell :=
  row.take at_ ++ row.drop (at_ + count) ++ blankRow count blank

def deleteCharsPlain (g : Grid) (n : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (deleteRow · g.cursorCol (g.deleteCount n) g.blankCell) }

/-- `DCH n`: the wide characters at both edges of the deleted cells are broken first. -/
def deleteChars (g : Grid) (n : Nat) : Grid :=
  let k := g.deleteCount n
  (if k = 0 then g
   else (g.breakWide g.cursorRow g.cursorCol).breakWide g.cursorRow (g.cursorCol + k - 1)).deleteCharsPlain n

/-- `ICH n`: `n` blanks are inserted at the cursor and the row is cut back to `cols` cells. -/
def insertRow (row : List Cell) (at_ count cols : Nat) (blank : Cell) : List Cell :=
  resizeList (insertAt row at_ (blankRow count blank)) cols Cell.blank

def insertCharsPlain (g : Grid) (n : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (insertRow · g.cursorCol (g.deleteCount n) g.cols g.blankCell) }

/-- `ICH n`: the wide character at the cursor, and the one whose right half would be pushed off
the row, are broken first. -/
def insertChars (g : Grid) (n : Nat) : Grid :=
  let k := g.deleteCount n
  (if k = 0 then g
   else
     let g' := g.breakWide g.cursorRow g.cursorCol
     if g.cursorCol + k + 1 ≤ g.cols then g'.breakWide g.cursorRow (g.cols - 1 - k) else g').insertCharsPlain n

/-- `ECH n`: `std::min(n, num_cols - cursor_col)` cells from the cursor are blanked, without shifting. -/
def eraseChars (g : Grid) (n : Nat) : Grid :=
  g.clearRow g.cursorRow g.cursorCol (g.cursorCol + g.deleteCount n)

/-- `DECSTBM`: both margins are clamped to the screen; a region of fewer than two rows is
ignored, otherwise the margins are set and the cursor goes home. -/
def setScrollRegion (g : Grid) (top bottom : Int) : Grid :=
  let t := clampTo top g.rows
  let b := clampTo bottom g.rows
  if t < b then { g with topMargin := t, bottomMargin := b, pendingWrap := false, cursorRow := 0, cursorCol := 0 }
  else g

/-- Whether the cursor is inside the scroll region. -/
def inRegion (g : Grid) : Bool := g.topMargin ≤ g.cursorRow && g.cursorRow ≤ g.bottomMargin

/-- `IL n`: inside the region, `n` blank rows are inserted at the cursor row. -/
def insertRows (g : Grid) (n : Nat) : Grid :=
  if g.inRegion then { g.shiftDown g.cursorRow n with cursorCol := 0, pendingWrap := false } else g

/-- `DL n`: inside the region, `n` rows are deleted at the cursor row. -/
def deleteRows (g : Grid) (n : Nat) : Grid :=
  if g.inRegion then { g.shiftUp g.cursorRow n with cursorCol := 0, pendingWrap := false } else g

/-- `SU n`. -/
def scrollRegionUp (g : Grid) (n : Nat) : Grid := g.shiftUp g.topMargin n

/-- `SD n`. -/
def scrollRegionDown (g : Grid) (n : Nat) : Grid := g.shiftDown g.topMargin n

def resize (g : Grid) (rows cols : Int) : Grid :=
  let r := atLeastOne rows
  let c := atLeastOne cols
  { rows := r, cols := c,
    cells := (resizeList g.cells r []).map (fun row => dropCutWide (resizeList row c Cell.blank) c),
    cursorRow := min g.cursorRow (r - 1), cursorCol := min g.cursorCol (c - 1),
    pendingWrap := false, pen := g.pen, topMargin := 0, bottomMargin := r - 1 }

end Grid

/-- One call to a public method of `Grid`. -/
inductive Op where
  | put (c : Char) (width : Nat)
  | comb (mark : Char)
  | lf
  | ri
  | cr
  | bs
  | move (row col : Int)
  | el (mode : EraseMode)
  | ed (mode : EraseMode)
  | dch (count : Nat)
  | resize (rows cols : Int)
  | pen (style : Style)
  | ich (count : Nat)
  | ech (count : Nat)
  | region (top bottom : Int)
  | il (count : Nat)
  | dl (count : Nat)
  | su (count : Nat)
  | sd (count : Nat)
  deriving Repr

def Grid.step (g : Grid) : Op → Grid
  | .put c w => g.putChar c w
  | .comb m => g.combineChar m
  | .lf => g.lineFeed
  | .ri => g.reverseIndex
  | .cr => g.carriageReturn
  | .bs => g.backspace
  | .move r c => g.moveCursor r c
  | .el m => g.eraseInLine m
  | .ed m => g.eraseInDisplay m
  | .dch n => g.deleteChars n
  | .resize r c => g.resize r c
  | .pen s => g.setPen s
  | .ich n => g.insertChars n
  | .ech n => g.eraseChars n
  | .region t b => g.setScrollRegion t b
  | .il n => g.insertRows n
  | .dl n => g.deleteRows n
  | .su n => g.scrollRegionUp n
  | .sd n => g.scrollRegionDown n

def Grid.run (g : Grid) (ops : List Op) : Grid := ops.foldl Grid.step g

end Verification
