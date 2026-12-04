#!/usr/bin/env python3
"""Compile every fenced C++ snippet independently using the C++17 standard."""
from __future__ import annotations

import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
COMPILER = shutil.which("g++") or shutil.which("clang++")
FENCE = re.compile(r"```(cpp|c\+\+)\s*\n(.*?)```", re.IGNORECASE | re.DOTALL)


def main() -> int:
    if COMPILER is None:
        print("ERROR: Install g++ or clang++ to run the C++17 syntax check.", file=sys.stderr)
        return 2

    notes = sorted(
        path for path in ROOT.rglob("*.md")
        if path.parts[-2] not in {"templates"}
    )
    checked = 0
    failures: list[str] = []

    with tempfile.TemporaryDirectory(prefix="dsa-cpp-check-") as temp_dir:
        temp = Path(temp_dir)
        for note in notes:
            if note.name in {"README.md", "INDEX.md", "ROADMAP.md", "PROGRESS.md", "REVISION.md", "CONTRIBUTING.md"}:
                continue
            content = note.read_text(encoding="utf-8")
            for number, match in enumerate(FENCE.finditer(content), start=1):
                snippet = match.group(2)
                source = temp / f"snippet_{checked + 1}.cpp"
                source.write_text(snippet + "\n", encoding="utf-8")
                command = [COMPILER, "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", "-fsyntax-only", str(source)]
                result = subprocess.run(command, capture_output=True, text=True)
                checked += 1
                if result.returncode != 0:
                    relative = note.relative_to(ROOT)
                    failures.append(f"{relative} (C++ block {number})\n{result.stdout}{result.stderr}")

    if failures:
        print(f"FAILED: {len(failures)} of {checked} C++ snippets did not compile.\n")
        for failure in failures:
            print(failure)
            print("-" * 72)
        return 1

    print(f"OK: all {checked} C++ snippets compile with {COMPILER} using -std=c++17.")
    print("Note: this checks syntax and compilation, not runtime behavior.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
