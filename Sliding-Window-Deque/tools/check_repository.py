#!/usr/bin/env python3
"""Validate the Markdown structure and navigation of this study repository."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
EXPECTED_PROBLEMS = 15
REQUIRED = [
    "## Problem", "## When to recognize this pattern", "## Core idea",
    "## Window / data-structure invariant", "## Worked example", "## Complexity",
    "## Implementation", "## Edge cases and assumptions", "## Active-recall prompts",
    "## Revision log",
]

def main() -> int:
    problems = sorted(p for p in ROOT.glob("[0-9][0-9]-*/*.md") if p.name != "README.md")
    errors = []
    if len(problems) != EXPECTED_PROBLEMS:
        errors.append(f"Expected {EXPECTED_PROBLEMS} problem notes, found {len(problems)}")
    for path in problems:
        text = path.read_text(encoding="utf-8")
        for section in REQUIRED:
            if section not in text:
                errors.append(f"{path.relative_to(ROOT)}: missing {section}")
        if text.count("```") % 2:
            errors.append(f"{path.relative_to(ROOT)}: unbalanced fenced code blocks")
        if "```cpp" not in text:
            errors.append(f"{path.relative_to(ROOT)}: no C++ implementation block")
    # Check ordinary relative Markdown links in all repository Markdown files.
    link_re = re.compile(r"\[[^\]]+\]\(([^)]+)\)")
    for path in ROOT.rglob("*.md"):
        text = path.read_text(encoding="utf-8")
        for raw in link_re.findall(text):
            target = raw.split("#", 1)[0]
            if not target or "://" in target or target.startswith("mailto:"):
                continue
            from urllib.parse import unquote
            candidate = (path.parent / unquote(target)).resolve()
            try:
                candidate.relative_to(ROOT.resolve())
            except ValueError:
                errors.append(f"{path.relative_to(ROOT)}: link escapes repository: {raw}")
                continue
            if not candidate.exists():
                errors.append(f"{path.relative_to(ROOT)}: broken link: {raw}")
    # Ensure all top-level index links point to present files.
    readme = (ROOT / "README.md").read_text(encoding="utf-8")
    if "## Problem index" not in readme:
        errors.append("README.md: missing Problem index")
    if errors:
        print("Repository check FAILED:")
        for error in errors:
            print(f"- {error}")
        return 1
    print(f"Repository check passed: {len(problems)} problem notes; required sections, code fences, and local links are valid.")
    print("Note: this is a documentation integrity check, not an algorithm test or C++ compilation suite.")
    return 0

if __name__ == "__main__":
    sys.exit(main())
