#!/usr/bin/env python3
"""Check relative Markdown links and problem/source/solution pairings."""
from pathlib import Path
from urllib.parse import unquote
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
errors = []
checked = 0

for md in ROOT.rglob("*.md"):
    if "source-notes" in md.parts:
        continue
    text = md.read_text(encoding="utf-8")
    for raw in re.findall(r"\[[^\]]*\]\(([^)]+)\)", text):
        target = raw.split("#", 1)[0]
        if not target or "://" in target or target.startswith("mailto:"):
            continue
        target = unquote(target)
        path = (md.parent / target).resolve()
        checked += 1
        if not path.exists():
            errors.append(f"{md.relative_to(ROOT)} -> {raw}")

for note in ROOT.joinpath("problems").rglob("*.md"):
    if note.name == "README.md":
        continue
    text = note.read_text(encoding="utf-8")
    match = re.search(r"\[Open solution source\]\(([^)]+)\)", text)
    if not match:
        errors.append(f"{note.relative_to(ROOT)}: missing solution link")
        continue
    solution = (note.parent / unquote(match.group(1))).resolve()
    if not solution.exists():
        errors.append(f"{note.relative_to(ROOT)}: missing solution file {solution}")

if errors:
    print("Broken links:")
    print("\n".join(errors))
    sys.exit(1)
print(f"Markdown link check passed ({checked} relative links checked).")
