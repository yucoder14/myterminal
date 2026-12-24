#!/usr/bin/env python3
"""Run random op sequences through the Lean model of Grid and the real C++ Grid, and compare."""

import argparse
import random
import subprocess
import sys
from pathlib import Path

VERIFICATION = Path(__file__).resolve().parent.parent
REPO = VERIFICATION.parent
DRIVER = REPO / "build" / "verification" / "grid_driver"
GRIDSIM = VERIFICATION / ".lake" / "build" / "bin" / "gridsim"


def build():
    subprocess.run(["lake", "build", "gridsim"], cwd=VERIFICATION, check=True, capture_output=True)
    DRIVER.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(
        ["c++", "-std=c++17", "-Wall", "-Wextra", f"-I{REPO / 'include'}",
         str(VERIFICATION / "cross" / "grid_driver.cpp"), str(REPO / "src" / "widgets" / "terminal" / "core" / "layers" / "Grid.cpp"),
         str(REPO / "src" / "widgets" / "terminal" / "core" / "layers" / "Screen.cpp"), str(REPO / "src" / "widgets" / "terminal" / "core" / "parsers" / "ParsedAnsi.cpp"),
         str(REPO / "src" / "widgets" / "terminal" / "core" / "parsers" / "Utf8Codec.cpp"),
         "-o", str(DRIVER)],
        check=True,
    )


def random_color(rng):
    kind = rng.choice([0, 0, 1, 2])
    if kind == 1:
        return f"1 {rng.randint(0, 255)} 0 0"
    if kind == 2:
        return f"2 {rng.randint(0, 255)} {rng.randint(0, 255)} {rng.randint(0, 255)}"
    return "0 0 0 0"


def random_op(rng):
    kind = rng.choices(
        ["put", "wide", "comb", "lf", "ri", "cr", "bs", "move", "el", "ed", "dch", "resize", "pen",
         "ich", "ech", "region", "il", "dl", "su", "sd"],
        weights=[30, 12, 6, 12, 10, 6, 6, 12, 8, 6, 8, 2, 8, 6, 6, 10, 6, 6, 4, 4],
    )[0]
    if kind == "put":
        return f"put {rng.randint(32, 126)} 1"
    if kind == "wide":
        return f"put {rng.randint(0xAC00, 0xD7A3)} 2"
    if kind == "comb":
        return f"comb {rng.randint(0x300, 0x36F)}"
    if kind == "move":
        return f"move {rng.randint(-3, 8)} {rng.randint(-3, 8)}"
    if kind in ("el", "ed"):
        return f"{kind} {rng.randint(-1, 4)}"
    if kind in ("dch", "ich", "ech", "il", "dl", "su", "sd"):
        return f"{kind} {rng.randint(0, 8)}"
    if kind == "region":
        top = rng.randint(-1, 4)
        return f"region {top} {top + rng.randint(-1, 4)}"
    if kind == "pen":
        return f"pen {random_color(rng)} {random_color(rng)} {rng.randint(0, 127)}"
    if kind == "resize":
        return f"resize {rng.randint(-1, 7)} {rng.randint(-1, 7)}"
    return kind


def random_sequence(rng):
    ops = [f"init {rng.randint(-1, 7)} {rng.randint(-1, 6)}"]
    ops += [random_op(rng) for _ in range(rng.randint(0, 60))]
    return "\n".join(ops) + "\n"


def run(binary, text):
    result = subprocess.run([str(binary)], input=text, capture_output=True, text=True)
    return result.returncode, result.stdout, result.stderr


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--runs", type=int, default=200)
    parser.add_argument("--seed", type=int, default=0)
    args = parser.parse_args()

    build()
    rng = random.Random(args.seed)
    for i in range(args.runs):
        text = random_sequence(rng)
        lean = run(GRIDSIM, text)
        cpp = run(DRIVER, text)
        if lean != cpp:
            print(f"mismatch on run {i} (seed {args.seed})\n--- ops\n{text}--- lean\n{lean[1]}{lean[2]}--- c++\n{cpp[1]}{cpp[2]}")
            return 1
    print(f"{args.runs} runs, no mismatches (seed {args.seed})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
