#!/usr/bin/env python3
"""Lightweight repository checks; no third-party dependencies required."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PROBLEMS = ROOT / "problems"
errors = []
notes = sorted(PROBLEMS.rglob("*.md"))
if len(notes) != 36:
    errors.append(f"Expected 36 problem notes, found {len(notes)}")

for path in notes:
    text = path.read_text(encoding="utf-8")
    rel = path.relative_to(ROOT)
    if not text.startswith("---\n"):
        errors.append(f"{rel}: missing YAML front matter")
    else:
        end = text.find("\n---\n", 4)
        if end < 0:
            errors.append(f"{rel}: unterminated YAML front matter")
        else:
            metadata = text[4:end]
            for field in ("title:", "category:", "pattern:", "language:"):
                if field not in metadata:
                    errors.append(f"{rel}: missing metadata field {field}")
    fences = re.findall(r"^```", text, flags=re.M)
    if len(fences) % 2:
        errors.append(f"{rel}: unmatched fenced code block")
    if "## Active-recall checkpoints" not in text:
        errors.append(f"{rel}: missing active-recall checkpoints")

# Validate local Markdown links in repository Markdown files.
for path in ROOT.rglob("*.md"):
    text = path.read_text(encoding="utf-8")
    for raw in re.findall(r"\[[^\]]*\]\(([^)]+)\)", text):
        target = raw.split("#", 1)[0].strip()
        if not target or re.match(r"^[a-zA-Z][a-zA-Z0-9+.-]*:", target):
            continue
        candidate = (path.parent / target).resolve()
        if not candidate.exists():
            errors.append(f"{path.relative_to(ROOT)}: broken link {raw}")

if errors:
    print("Repository validation failed:")
    for error in errors:
        print(f"- {error}")
    sys.exit(1)

print(f"OK: {len(notes)} problem notes, metadata, recall checkpoints, code fences, and local links validated.")
