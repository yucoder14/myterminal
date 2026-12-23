/-!
# A model of `Grid`

A line-by-line model of the alternate screen in `src/layers/Grid.cpp`.
Each C++ method is one pure function from `Grid` to `Grid`.

The C++ code stores sizes and the cursor as `int` and clamps them; here they are `Nat`,
and the arguments that the C++ code clamps (`moveCursor`, `resize`, the constructor)
take an `Int` and clamp it the same way.
-/

namespace Verification

/-- `include/values/Color.h`: the default colour, a palette index or 24-bit RGB. -/
inductive Color where
  | default
  | indexed (n : Nat)
  | rgb (r g b : Nat)
  deriving DecidableEq, Repr, Inhabited

/-- `include/values/Style.h`: how a cell is drawn. -/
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

/-- `include/values/Cell.h`: one character cell; keycode `0` means empty. -/
structure Cell where
  keycode : Char := '\x00'
  style : Style := {}
  deriving DecidableEq, Repr, Inhabited

def Cell.blank : Cell := {}

/-- `Screen::blankCell`: an erased cell keeps only the pen's background (background color erase). -/
def Cell.blankWith (pen : Style) : Cell := { style := { background := pen.background } }

/-- `include/values/EraseMode.h`, plus `other` for any parameter without a name. -/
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

def clearRow (g : Grid) (row b e : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == row) (clearRange · b (min e g.cols) g.blankCell) }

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

/-- The second step of `putChar`: `cells[cursor_row][cursor_col] = Cell{c, getPen()}`. -/
def writeAtCursor (g : Grid) (c : Char) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (·.set g.cursorCol { keycode := c, style := g.pen }) }

/-- The last step of `putChar`: set the pending wrap in the last column, otherwise move right. -/
def advance (g : Grid) : Grid :=
  if g.cursorCol == g.cols - 1 then { g with pendingWrap := true }
  else { g with cursorCol := g.cursorCol + 1 }

def putChar (g : Grid) (c : Char) : Grid :=
  (g.takeWrap.writeAtCursor c).advance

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

def deleteChars (g : Grid) (n : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (deleteRow · g.cursorCol (g.deleteCount n) g.blankCell) }

/-- `ICH n`: `n` blanks are inserted at the cursor and the row is cut back to `cols` cells. -/
def insertRow (row : List Cell) (at_ count cols : Nat) (blank : Cell) : List Cell :=
  resizeList (insertAt row at_ (blankRow count blank)) cols Cell.blank

def insertChars (g : Grid) (n : Nat) : Grid :=
  { g with cells := mapRowsWhere g.cells (· == g.cursorRow) (insertRow · g.cursorCol (g.deleteCount n) g.cols g.blankCell) }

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
    cells := (resizeList g.cells r []).map (resizeList · c Cell.blank),
    cursorRow := min g.cursorRow (r - 1), cursorCol := min g.cursorCol (c - 1),
    pendingWrap := false, pen := g.pen, topMargin := 0, bottomMargin := r - 1 }

end Grid

/-- One call to a public method of `Grid`. -/
inductive Op where
  | put (c : Char)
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
  | .put c => g.putChar c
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
