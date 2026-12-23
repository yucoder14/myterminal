import Verification

open Verification

def parseInt (s : String) : Except String Int :=
  match s.toInt? with
  | some n => .ok n
  | none => .error s!"not a number: {s}"

def parseOp (line : String) : Except String Op := do
  match line.splitOn " " |>.filter (· ≠ "") with
  | ["put", b] => return .put (Char.ofNat (← parseInt b).toNat)
  | ["lf"] => return .lf
  | ["ri"] => return .ri
  | ["cr"] => return .cr
  | ["bs"] => return .bs
  | ["move", r, c] => return .move (← parseInt r) (← parseInt c)
  | ["el", m] => return .el (EraseMode.ofInt (← parseInt m))
  | ["ed", m] => return .ed (EraseMode.ofInt (← parseInt m))
  | ["dch", n] => return .dch (← parseInt n).toNat
  | ["resize", r, c] => return .resize (← parseInt r) (← parseInt c)
  | _ => throw s!"unknown op: {line}"

def render (g : Grid) : String :=
  let header := s!"{g.rows} {g.cols} {g.cursorRow} {g.cursorCol}"
  let rows := g.cells.map fun row => " ".intercalate (row.map fun c => toString c.keycode.toNat)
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
