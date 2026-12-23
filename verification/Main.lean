import Verification

open Verification

def parseInt (s : String) : Except String Int :=
  match s.toInt? with
  | some n => .ok n
  | none => .error s!"not a number: {s}"

def parseColor (kind a b c : String) : Except String Color := do
  match ← parseInt kind with
  | 1 => return .indexed (← parseInt a).toNat
  | 2 => return .rgb (← parseInt a).toNat (← parseInt b).toNat (← parseInt c).toNat
  | _ => return .default

def parseStyle (fk fa fb fc bk ba bb bc attrs : String) : Except String Style := do
  let bits := (← parseInt attrs).toNat
  let bit (i : Nat) : Bool := (bits >>> i) % 2 == 1
  return { foreground := ← parseColor fk fa fb fc, background := ← parseColor bk ba bb bc,
           bold := bit 0, dim := bit 1, italic := bit 2, underline := bit 3,
           inverse := bit 4, hidden := bit 5, strikethrough := bit 6 }

def parseOp (line : String) : Except String Op := do
  match line.splitOn " " |>.filter (· ≠ "") with
  | ["put", b, w] => return .put (Char.ofNat (← parseInt b).toNat) (← parseInt w).toNat
  | ["comb", b] => return .comb (Char.ofNat (← parseInt b).toNat)
  | ["lf"] => return .lf
  | ["ri"] => return .ri
  | ["cr"] => return .cr
  | ["bs"] => return .bs
  | ["move", r, c] => return .move (← parseInt r) (← parseInt c)
  | ["el", m] => return .el (EraseMode.ofInt (← parseInt m))
  | ["ed", m] => return .ed (EraseMode.ofInt (← parseInt m))
  | ["dch", n] => return .dch (← parseInt n).toNat
  | ["resize", r, c] => return .resize (← parseInt r) (← parseInt c)
  | ["ich", n] => return .ich (← parseInt n).toNat
  | ["ech", n] => return .ech (← parseInt n).toNat
  | ["region", t, b] => return .region (← parseInt t) (← parseInt b)
  | ["il", n] => return .il (← parseInt n).toNat
  | ["dl", n] => return .dl (← parseInt n).toNat
  | ["su", n] => return .su (← parseInt n).toNat
  | ["sd", n] => return .sd (← parseInt n).toNat
  | ["pen", fk, fa, fb, fc, bk, ba, bb, bc, attrs] => return .pen (← parseStyle fk fa fb fc bk ba bb bc attrs)
  | _ => throw s!"unknown op: {line}"

def renderColor : Color → String
  | .default => "d"
  | .indexed n => s!"i{n}"
  | .rgb r g b => s!"r{r},{g},{b}"

def renderAttrs (s : Style) : Nat :=
  [s.bold, s.dim, s.italic, s.underline, s.inverse, s.hidden, s.strikethrough].foldr
    (fun b acc => 2 * acc + (if b then 1 else 0)) 0

def renderWidth : CellWidth → Nat
  | .narrow => 0
  | .wide => 1
  | .spacer => 2

def renderCell (c : Cell) : String :=
  let marks := "+".intercalate (c.combining.map (fun m => toString m.toNat))
  s!"{c.keycode.toNat}/{renderColor c.style.foreground}/{renderColor c.style.background}/{renderAttrs c.style}/{renderWidth c.width}/{marks}"

def render (g : Grid) : String :=
  let header := s!"{g.rows} {g.cols} {g.cursorRow} {g.cursorCol}"
  let rows := g.cells.map fun row => " ".intercalate (row.map renderCell)
  "\n".intercalate (header :: rows)

partial def readLines (stream : IO.FS.Stream) (acc : Array String) : IO (Array String) := do
  let line ← stream.getLine
  if line.isEmpty then return acc
  let line := line.trimAsciiEnd.toString
  readLines stream (if line.isEmpty then acc else acc.push line)

def main : IO UInt32 := do
  let lines ← readLines (← IO.getStdin) #[]
  let result : Except String Grid := do
    match lines.toList with
    | first :: rest =>
      let g : Grid ← match first.splitOn " " with
        | ["init", r, c] => pure (Grid.init (← parseInt r) (← parseInt c))
        | _ => throw s!"expected init, got: {first}"
      let ops ← rest.mapM parseOp
      return g.run ops
    | [] => throw "empty input"
  match result with
  | .ok g => IO.println (render g); return 0
  | .error e => IO.eprintln e; return 1
