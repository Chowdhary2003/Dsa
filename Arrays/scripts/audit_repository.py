#!/usr/bin/env python3
"""Check metadata, code fences, tracker coverage, and relative Markdown links."""
from pathlib import Path
from urllib.parse import unquote
import csv
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
EXCLUDED = {"templates", "study", "scripts"}
notes = []
for folder in ROOT.iterdir():
    if folder.is_dir() and folder.name not in EXCLUDED and not folder.name.startswith("."):
        notes.extend(sorted(p for p in folder.glob("*.md") if p.name != "README.md"))

errors = []
solution_only = 0
for path in notes:
    rel = path.relative_to(ROOT)
    text = path.read_text(encoding="utf-8", errors="replace")
    if not text.startswith("---\n"):
        errors.append(f"{rel}: missing YAML frontmatter")
        frontmatter = ""
    else:
        parts = text.split("---\n", 2)
        frontmatter = parts[1] if len(parts) == 3 else ""
        if not frontmatter:
            errors.append(f"{rel}: malformed YAML frontmatter")

    for key in ("title:", "topic:", "language:", "review_status:", "content_status:"):
        if key not in frontmatter:
            errors.append(f"{rel}: missing frontmatter field {key[:-1]}")

    topic_match = re.search(r'^topic:\s*["\']?([^"\'\n]+)', frontmatter, flags=re.M)
    if topic_match and topic_match.group(1).strip() != rel.parent.name:
        errors.append(f"{rel}: topic metadata does not match its folder")

    fences = re.findall(r"^```", text, flags=re.M)
    if len(fences) % 2:
        errors.append(f"{rel}: unbalanced fenced code blocks")
    if not re.search(r"^```cpp\s*$", text, flags=re.M):
        errors.append(f"{rel}: no ```cpp code block found")
    if "content_status: solution-only" in frontmatter:
        solution_only += 1

# Every problem note must have exactly one corresponding tracker row.
tracker = ROOT / "study" / "REVISION_TRACKER.csv"
tracker_paths = []
if not tracker.exists():
    errors.append("study/REVISION_TRACKER.csv: missing tracker")
else:
    with tracker.open(encoding="utf-8-sig", newline="") as handle:
        rows = list(csv.DictReader(handle))
    for row in rows:
        note_path = (tracker.parent / row.get("note_path", "")).resolve()
        try:
            note_path.relative_to(ROOT.resolve())
        except ValueError:
            errors.append(f"tracker: note path escapes repository: {row.get('note_path', '')}")
            continue
        if not note_path.exists():
            errors.append(f"tracker: missing note path: {row.get('note_path', '')}")
        tracker_paths.append(note_path)

    if len(tracker_paths) != len(set(tracker_paths)):
        errors.append("tracker: duplicate note paths found")
    if len(tracker_paths) != len(notes):
        errors.append(f"tracker: {len(tracker_paths)} rows for {len(notes)} notes")
    missing_rows = {p.resolve() for p in notes} - set(tracker_paths)
    if missing_rows:
        errors.append(f"tracker: {len(missing_rows)} problem notes are not tracked")

# Validate relative Markdown links; skip fenced code, anchors, and external URLs.
markdown_files = [ROOT / "README.md", ROOT / "CONTRIBUTING.md", *notes]
markdown_files += list((ROOT / "study").glob("*.md"))
markdown_files += list((ROOT / "templates").glob("*.md"))
markdown_files += [
    p
    for folder in ROOT.iterdir()
    if folder.is_dir() and folder.name not in EXCLUDED and not folder.name.startswith(".")
    for p in folder.glob("README.md")
]

for path in markdown_files:
    if not path.exists():
        continue
    body = path.read_text(encoding="utf-8", errors="replace")
    body = re.sub(r"```.*?```", "", body, flags=re.S)
    for target in re.findall(r"\]\(([^)]+)\)", body):
        target = target.split("#", 1)[0]
        if not target or re.match(r"^(https?://|mailto:)", target):
            continue
        target_path = (path.parent / unquote(target)).resolve()
        try:
            target_path.relative_to(ROOT.resolve())
        except ValueError:
            errors.append(f"{path.relative_to(ROOT)}: link escapes repository: {target}")
            continue
        if not target_path.exists():
            errors.append(f"{path.relative_to(ROOT)}: broken link: {target}")

print(f"Problem notes checked: {len(notes)}")
print(f"Solution-only notes flagged for enrichment: {solution_only}")
print(f"Revision tracker rows checked: {len(tracker_paths)}")
if errors:
    print(f"Issues found: {len(errors)}")
    for error in errors:
        print(f" - {error}")
    sys.exit(1)
print("Repository structure checks passed.")
