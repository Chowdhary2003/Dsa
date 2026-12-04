#!/usr/bin/env python3
"""Run a C++17 syntax-only compilation for every fenced C++ solution."""
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
COMPILER = shutil.which("g++") or shutil.which("clang++")


def main() -> int:
    if not COMPILER:
        print("No g++ or clang++ compiler found. Install a C++17 compiler and retry.", file=sys.stderr)
        return 2

    notes = sorted(ROOT.glob("[0-9][0-9]-*/*.md"))
    failures = []
    compiled = 0
    with tempfile.TemporaryDirectory(prefix="sliding-window-cpp-") as temp:
        temp_dir = Path(temp)
        for note in notes:
            text = note.read_text(encoding="utf-8")
            blocks = re.findall(r"```cpp\s*\n(.*?)\n```", text, flags=re.DOTALL)
            if len(blocks) != 1:
                failures.append(f"{note.relative_to(ROOT)}: expected exactly one C++ block, found {len(blocks)}")
                continue
            source = temp_dir / f"snippet_{compiled}.cpp"
            source.write_text(blocks[0] + "\n", encoding="utf-8")
            result = subprocess.run(
                [COMPILER, "-std=c++17", "-fsyntax-only", str(source)],
                capture_output=True,
                text=True,
            )
            if result.returncode:
                failures.append(f"{note.relative_to(ROOT)}:\n{result.stderr.strip()}")
            else:
                compiled += 1

    if failures:
        print("C++ snippet check FAILED:")
        for failure in failures:
            print(f"\n- {failure}")
        return 1
    print(f"C++ syntax check passed: {compiled} snippets compiled with {COMPILER} in C++17 mode.")
    print("This verifies syntax only; it does not replace behavioral tests against problem constraints.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
