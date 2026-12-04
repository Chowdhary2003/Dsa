#!/usr/bin/env python3
"""Syntax-check every fenced C++ block using g++ in C++17 mode."""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
compiler = shutil.which("g++")
if compiler is None:
    print("g++ was not found; install a C++ compiler to run this check.", file=sys.stderr)
    sys.exit(2)

blocks = []
for note in sorted((ROOT / "problems").rglob("*.md")):
    text = note.read_text(encoding="utf-8")
    for number, code in enumerate(re.findall(r"```cpp\n(.*?)```", text, re.S), start=1):
        blocks.append((note.relative_to(ROOT), number, code))

failures = []
with tempfile.TemporaryDirectory(prefix="stack-queue-cpp-") as temp:
    temp_path = Path(temp)
    for index, (note, number, code) in enumerate(blocks):
        source = temp_path / f"block_{index}.cpp"
        source.write_text(code, encoding="utf-8")
        result = subprocess.run(
            [compiler, "-std=c++17", "-Wall", "-Wextra", "-fsyntax-only", str(source)],
            capture_output=True,
            text=True,
        )
        if result.returncode:
            failures.append((note, number, result.stderr))

if failures:
    print(f"C++ syntax check failed for {len(failures)} of {len(blocks)} blocks:")
    for note, number, message in failures:
        print(f"\n--- {note} (C++ block {number}) ---\n{message}")
    sys.exit(1)

print(f"OK: all {len(blocks)} fenced C++ blocks pass g++ -std=c++17 syntax checks.")
