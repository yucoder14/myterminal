# Lessons from master_v2 and master_v3

A summary of a design review comparing the two rewrites of myterminal, and
what the comparison says about choosing architecture.

## The two branches

Both branches start from `c8ebba1`. master_v2 grew over about 130 commits;
master_v3 is a from-scratch rewrite in one commit (`ad0f71b`) with about half
the code (4.7k vs. 9.4k lines).

| | master_v2 (deep) | master_v3 (shallow) |
|---|---|---|
| Layout | 7 layers, deep directory tree, headers apart from sources | Flat `src/` plus `src/values/` |
| Terminal model | Abstract `Screen`: `LineBuffer` (main) and `Grid` (alt), switched by `RenderGrid` | One concrete `Screen` with two `Buffer`s |
| Parsing | `PtyParser` → `deque<PtyData>` → `ParsedAnsi` → dispatch tables | One `PtyParser` state machine calling `Screen` directly |
| GUI ↔ core | `Terminal` facade (returns bytes) plus `Viewport` | `TerminalPane` holds `Shell`, `Screen`, `PtyParser` |
| Pty I/O | Event-driven (`AddSourceForFD`) | 8 ms `wxTimer` polling |
| Resize | Reflows logical lines | Truncates columns |
| Widgets | `MyTerminalApp` → `Pages<Pane>` → `Pane` → `wxTerminal` | `MainFrame` → `TabPage` → `TerminalPane` |
| Ownership | `unique_ptr<…, WindowDestroyer>`, closing travels up as events | wx parent/child, `std::function` callbacks |
| Assurance | Lean proofs of `Grid`, metrics, extensive docs | `ctest` core tests, GUI smoke test |

### Strengths of v2 over v3

- Reflow on resize.
- No idle CPU: the event loop wakes the app only when the pty has output.
- A wx-free facade whose input calls return bytes, so key and mouse encodings
  are testable without a window.
- Explicit ownership and a single close path.
- Narrow classes, readable documentation, formal proofs.

### Strengths of v3 over v2

- Much wider xterm coverage: main-screen scroll regions, IL/DL/RI, charsets,
  origin mode, tab stops, OSC titles, bracketed paste, synchronized output,
  DECRQM.
- Selection, copy and paste, context menu, capped scrollback.
- Half the code; one screen model with no cross-class synchronization.
- CSI dispatch that handles prefixes and intermediates naturally.
- The build enforces the wx-free core (`terminal_core` library); real tests.
- Id-based pane layout, which makes features such as tmux-style windows
  (several layouts per tab, moving panes between them) a local change in
  `TabPage`.

## Deep vs. shallow

The useful question is not how many layers there are, but **what each
boundary hides and whether that is worth its cost**. In Ousterhout's terms, a
*deep module* hides a lot behind a small interface. By that measure:

- v2 has many layers, and several are shallow modules: `ParsedAnsi`, `Pen`,
  `Viewport`, `Pages<Page>` each cost a translation type, duplicated state or
  synchronization, and hide little.
- v3 has few layers, and its `Screen` is a deep module: five entry points
  hide all of VT semantics.

**Layers are not the only way to keep classes narrow.** A module can be split
horizontally, by composition: `Screen` can keep its small interface while
owning a `Buffer`, `Scrollback`, `Modes`, `Pen` and `TabStops` that nobody
outside sees.

## What went wrong in v2

The root cause was **mapping every concept in the mental model one to one onto
a class boundary**, plus **one abstraction that encoded the wrong
difference**. Layers above then had to compensate:

- Splitting the screens into `LineBuffer` and `Grid` made `RenderGrid`
  necessary, only to switch between them and hold the state neither owned.
- `Viewport` pointed into `LineBuffer`'s internal layout, which forced
  revision and epoch counters to keep the two in step.
- The two parsers are a split by processing step (tokenize, then parse), not
  by hidden decision: knowledge of CSI syntax ended up in three places.

Corrections to the self-diagnosis:

- The mental model itself was not the flaw; turning every concept into a
  boundary was. Concepts can live as namespaces, file sections, private
  member structs or functions.
- Screen switching belongs in `Screen`. Scroll *contents* belong in the model,
  but the scroll *position* is view state: with mirrored panes or reattached
  sessions, each view needs its own. v2 was right to separate it and wrong to
  couple it to `LineBuffer`'s internals.
- Several v2 boundaries were genuinely good and are worth keeping: RAII
  `Shell`, the byte-returning facade, the reactor I/O, the wx-free core.

## Two structures, not one stack

A terminal emulator has two structures that v2 drew as one seven-layer stack:

```
Containment:  App → Frame → Tab → Layout → Pane
Pipeline:     Pane displays a Session{ Shell → Parser → Screen }
Screen:       one deep module, composed of Buffer×2, Scrollback, Modes, Pen, TabStops
```

- Containment is what holds what and how things open and close. It comes from
  the product requirements and is the most stable part of the design.
- The pipeline stages are collaborators, not containers.
- Call the OS window `Frame` so that "window" is free for tmux-style windows
  (a tab holding several `Layout`s).
- A wx-free `Session` that a `Pane` displays makes detach/reattach, mirroring
  and moving panes natural.

## Process lessons

1. **Sketch the whole system on one page before coding**: containment and
   pipeline, so that no layer is just a consequence of the one below it.
   Write the architecture doc first, as a hypothesis, and revise it as you
   learn.
2. **Treat the sketch as a hypothesis.** A first guess in an unfamiliar domain
   will be partly wrong; the cost in v2 came from never revisiting it, so each
   workaround became a foundation.
3. **Decide boundaries by asking "would I ever change one without the
   other?"**
   - A difference in data → a parameter or flag (main vs. alternate screen:
     `keepHistory`).
   - A difference in behaviour over shared invariants → the same class.
   - A difference in what changes independently → a boundary (parser vs.
     screen vs. renderer).
4. **Every code boundary should be able to name what it hides, what it is a
   test seam for, or what could be swapped behind it.**
5. **Read the domain's reference architecture first**: the VT500 parser
   (vt100.net), xterm's ctlseqs, and how mature emulators split parser, state
   and renderer.
6. **Watch for these signs of a wrong boundary:**
   - a class whose main job is coordinating two others;
   - revision counters or caches kept in step with another class;
   - pass-through methods;
   - special cases routed around the normal path;
   - known issues of the form "X can't do Y because of how Z is structured".

   When two appear around the same boundary, fix it while few layers depend
   on it.
7. **Measure depth empirically**: for the last ten features, count how many
   modules each touched. The right depth is where a typical feature touches
   one or two.

## Carrying v2's ideas into v3

Keep v3's flat structure and port three ideas from v2:

- fd-driven pty reads (with a one-shot timer only while synchronized output
  holds a frame);
- a thin wx-free facade (or `Session`) whose input calls return bytes;
- reflow on resize.

Then split `Screen` into components by composition, and add a `Layout` level
inside `TabPage` for tmux-style windows.
