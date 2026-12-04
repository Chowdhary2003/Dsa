#!/usr/bin/env python3
"""Check repository links, problem-note structure, and optional C++17 syntax."""

from __future__ import annotations

import argparse
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]
REQUIRED_NOTE_HEADINGS = (
    "## Core idea",
    "## Greedy choice and correctness",
    "## Complexity",
    "## Pitfalls and assumptions",
    "## C++17 implementation",
    "## Edge cases to rehearse",
    "## Active recall",
    "## Revision status",
)
LINK_RE = re.compile(r"!?\[[^\]]*\]\(([^)\s]+)(?:\s+[^)]*)?\)")
CPP_RE = re.compile(r"```cpp\s*\n(.*?)\n```", re.DOTALL)


def markdown_files() -> list[Path]:
    return sorted(p for p in ROOT.rglob("*.md") if ".git" not in p.parts)


def check_links(files: list[Path]) -> list[str]:
    errors: list[str] = []
    for source in files:
        text = source.read_text(encoding="utf-8")
        text = re.sub(r"```.*?```", "", text, flags=re.DOTALL)
        for target in LINK_RE.findall(text):
            if target.startswith(("http://", "https://", "mailto:", "#")):
                continue
            path_part = unquote(target.split("#", 1)[0].split("?", 1)[0])
            if not path_part:
                continue
            resolved = (source.parent / path_part).resolve()
            if not resolved.exists():
                errors.append(f"{source.relative_to(ROOT)}: broken link -> {target}")
    return errors


def check_note_structure(files: list[Path]) -> list[str]:
    errors: list[str] = []
    for path in files:
        if path.parent == ROOT or path.parts[-2] in {"templates"}:
            continue
        text = path.read_text(encoding="utf-8")
        if path.parts[-2].startswith(("01-", "02-", "03-", "04-", "05-", "06-", "90-")):
            missing = [heading for heading in REQUIRED_NOTE_HEADINGS if heading not in text]
            if missing:
                errors.append(
                    f"{path.relative_to(ROOT)}: missing headings: {', '.join(missing)}"
                )
            if "```cpp" not in text:
                errors.append(f"{path.relative_to(ROOT)}: missing C++17 code block")
    return errors


def compile_snippets(files: list[Path]) -> list[str]:
    compiler = shutil.which("g++") or shutil.which("clang++")
    if not compiler:
        return ["No g++ or clang++ compiler found; cannot run --compile."]
    errors: list[str] = []
    checked = 0

    with tempfile.TemporaryDirectory(prefix="greedy-snippets-") as temp_dir:
        temp_root = Path(temp_dir)
        for path in files:
            if path.parent == ROOT / "templates":
                continue
            text = path.read_text(encoding="utf-8")
            blocks = CPP_RE.findall(text)
            for block_index, code in enumerate(blocks, start=1):
                checked += 1
                cpp_path = temp_root / f"snippet_{checked}.cpp"
                cpp_path.write_text(code + "\n", encoding="utf-8")
                result = subprocess.run(
                    [compiler, "-std=c++17", "-Wall", "-Wextra", "-pedantic",
                     "-fsyntax-only", str(cpp_path)],
                    capture_output=True,
                    text=True,
                    check=False,
                )
                if result.returncode != 0:
                    detail = (result.stderr or result.stdout).strip()
                    errors.append(
                        f"{path.relative_to(ROOT)} (C++ block {block_index}):\n{detail}"
                    )
    if not errors:
        print(f"C++17 syntax check passed for {checked} snippet(s).")
    return errors


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--compile",
        action="store_true",
        help="also compile every fenced C++ snippet with -fsyntax-only",
    )
    args = parser.parse_args()

    files = markdown_files()
    errors = check_links(files) + check_note_structure(files)

    if args.compile:
        errors += compile_snippets(files)

    if errors:
        print("Repository checks failed:\n")
        for error in errors:
            print(f"- {error}")
        return 1

    print(f"Repository checks passed ({len(files)} Markdown files).")
    if not args.compile:
        print("Tip: run with --compile to syntax-check all C++ snippets.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
