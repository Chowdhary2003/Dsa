#!/usr/bin/env python3
"""Compile-check every solution snippet in one C++17 translation unit."""
from __future__ import annotations
import argparse
import pathlib
import shutil
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[1]
SOLUTION_ROOT = ROOT / "solutions"
HEADERS = [
    "algorithm", "array", "cmath", "climits", "cstddef", "cstdint", "deque",
    "functional", "iomanip", "iostream", "limits", "map", "numeric", "queue",
    "set", "stack", "string", "tuple", "unordered_map", "unordered_set",
    "utility", "vector"
]

def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--compiler", default=None, help="C++ compiler (default: g++ then clang++)")
    args = parser.parse_args()
    compiler = args.compiler or shutil.which("g++") or shutil.which("clang++")
    if not compiler:
        print("ERROR: install g++ or clang++ to run the syntax check", file=sys.stderr)
        return 2
    files = sorted(SOLUTION_ROOT.rglob("*.cpp"))
    if not files:
        print("ERROR: no solution files found", file=sys.stderr)
        return 2
    lines = [f"#include <{h}>" for h in HEADERS]
    lines.append("\n// Each snippet is isolated to allow repeated judge-style class/function names.\n")
    for i, path in enumerate(files):
        rel = path.relative_to(ROOT).as_posix()
        lines.append(f"namespace solution_{i} {{\n#include \"{rel}\"\n}} // namespace solution_{i}\n")
    with tempfile.TemporaryDirectory(prefix="dp-snippet-check-") as tmp:
        tmp_path = pathlib.Path(tmp)
        tu = tmp_path / "check_all.cpp"
        tu.write_text("\n".join(lines), encoding="utf-8")
        cmd = [compiler, "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-fsyntax-only", "-I", str(ROOT), str(tu)]
        result = subprocess.run(cmd, text=True, capture_output=True)
    if result.returncode:
        print(result.stdout, end="")
        print(result.stderr, end="", file=sys.stderr)
        print(f"FAILED: {len(files)} snippets checked with {compiler}", file=sys.stderr)
        return result.returncode
    print(f"PASS: {len(files)} C++17 snippets passed syntax checks with {compiler}")
    print("Note: syntax checking does not validate algorithmic correctness or runtime behavior.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
