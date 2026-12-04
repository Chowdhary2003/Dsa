#!/usr/bin/env python3
"""Validate repository metadata, Markdown fences, and relative Markdown links."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PROBLEM_DIRS = [
    "01-heap-fundamentals",
    "02-top-k-and-selection",
    "03-k-way-merge-and-aggregation",
    "04-streaming-and-online",
    "05-greedy-scheduling",
]
REQUIRED_FIELDS = (
    "id:", "topic:", "pattern:", "difficulty:", "language:",
    "source-preserved:", "review-status:",
)

errors = []
notes = []
for directory in PROBLEM_DIRS:
    folder = ROOT / directory
    if not folder.is_dir():
        errors.append(f"Missing topic folder: {directory}")
        continue
    for path in sorted(folder.glob("*.md")):
        notes.append(path)
        text = path.read_text(encoding="utf-8")
        if not text.startswith("---\n"):
            errors.append(f"{path.relative_to(ROOT)}: YAML front matter missing")
        else:
            end = text.find("\n---\n", 4)
            if end < 0:
                errors.append(f"{path.relative_to(ROOT)}: YAML front matter not closed")
            else:
                front = text[4:end]
                for field in REQUIRED_FIELDS:
                    if field not in front:
                        errors.append(f"{path.relative_to(ROOT)}: missing metadata field {field[:-1]}")
        if text.count("```") % 2:
            errors.append(f"{path.relative_to(ROOT)}: unbalanced Markdown code fences")

if len(notes) != 18:
    errors.append(f"Expected 18 problem notes, found {len(notes)}")

# Verify relative Markdown links (including README and review docs).
link_pattern = re.compile(r"(?<!)\[[^\]]*\]\(([^)]+)\)")
for path in ROOT.rglob("*.md"):
    text = path.read_text(encoding="utf-8")
    for target in link_pattern.findall(text):
        target = target.strip()
        if not target or target.startswith(("http://", "https://", "mailto:", "#")):
            continue
        target = target.split("#", 1)[0]
        if not target:
            continue
        candidate = (path.parent / target).resolve()
        try:
            candidate.relative_to(ROOT.resolve())
        except ValueError:
            errors.append(f"{path.relative_to(ROOT)}: link escapes repository: {target}")
            continue
        if not candidate.exists():
            errors.append(f"{path.relative_to(ROOT)}: broken link: {target}")

ids = []
for path in notes:
    text = path.read_text(encoding="utf-8")
    match = re.search(r"(?m)^id:\\s*(.+)$", text[:1000])
    if match:
        ids.append(match.group(1).strip().strip('"'))
if len(ids) != len(set(ids)):
    errors.append("Duplicate problem IDs found")

if errors:
    print("Repository validation failed:")
    for error in errors:
        print(f"- {error}")
    sys.exit(1)

print(f"Repository validation passed: {len(notes)} problem notes, metadata, code fences, links and IDs checked.")
