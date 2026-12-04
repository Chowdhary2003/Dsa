#!/usr/bin/env python3
"""Validate repository metadata, Markdown fences and local links."""
from pathlib import Path
from urllib.parse import unquote, urlparse
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
PROBLEM_DIRS = {
    "01-foundations", "02-pointer-techniques", "03-reversal-and-reordering",
    "04-sorting-and-merging", "05-doubly-and-multilevel", "06-advanced-patterns",
}
REQUIRED = {
    "id", "title", "category", "pattern", "difficulty", "time_complexity",
    "auxiliary_space", "review_status", "tags",
}
errors = []
notes = sorted(p for folder in PROBLEM_DIRS for p in (ROOT / folder).glob("*.md") if p.name != "README.md")
ids = {}

for path in notes:
    rel = path.relative_to(ROOT)
    text = path.read_text(encoding="utf-8")
    if not text.startswith("---\n"):
        errors.append(f"{rel}: missing YAML frontmatter")
        continue
    end = text.find("\n---\n", 4)
    if end < 0:
        errors.append(f"{rel}: frontmatter closing delimiter not found")
        continue
    front = text[4:end]
    fields = {}
    for line in front.splitlines():
        if ":" in line:
            key, value = line.split(":", 1)
            fields[key.strip()] = value.strip().strip('"')
    missing = REQUIRED - fields.keys()
    if missing:
        errors.append(f"{rel}: missing metadata fields: {', '.join(sorted(missing))}")
    note_id = fields.get("id")
    if note_id:
        if note_id in ids:
            errors.append(f"{rel}: duplicate id {note_id!r} also used by {ids[note_id]}")
        ids[note_id] = rel
    if fields.get("category") not in {d for d in ("foundations", "pointer-techniques", "reversal-reordering", "sorting-merging", "doubly-multilevel", "advanced-patterns")}:
        errors.append(f"{rel}: unknown category {fields.get('category')!r}")

    body = text[end + 5:]
    fence_count = len(re.findall(r"(?m)^\s*```", body))
    if fence_count % 2:
        errors.append(f"{rel}: odd number of Markdown code-fence delimiters ({fence_count})")

    # Validate Markdown links and image links; ignore external URLs and anchors.
    for match in re.finditer(r"!?\[[^\]]*\]\(([^)]+)\)", body):
        raw = match.group(1).strip().split()[0].strip("<>")
        parsed = urlparse(raw)
        if parsed.scheme or parsed.netloc or raw.startswith("#"):
            continue
        target = unquote(parsed.path)
        if not target:
            continue
        resolved = (path.parent / target).resolve()
        try:
            resolved.relative_to(ROOT.resolve())
        except ValueError:
            errors.append(f"{rel}: link escapes repository: {raw}")
            continue
        if not resolved.exists():
            errors.append(f"{rel}: broken local link: {raw}")

# Validate root-level local links too.
for path in [ROOT / "README.md", *ROOT.glob("*.md"), *ROOT.glob("*/README.md")]:
    if not path.exists() or path in notes:
        continue
    text = path.read_text(encoding="utf-8")
    for match in re.finditer(r"!?\[[^\]]*\]\(([^)]+)\)", text):
        raw = match.group(1).strip().split()[0].strip("<>")
        parsed = urlparse(raw)
        if parsed.scheme or parsed.netloc or raw.startswith("#"):
            continue
        target = unquote(parsed.path)
        if not target:
            continue
        resolved = (path.parent / target).resolve()
        try:
            resolved.relative_to(ROOT.resolve())
        except ValueError:
            errors.append(f"{path.relative_to(ROOT)}: link escapes repository: {raw}")
            continue
        if not resolved.exists():
            errors.append(f"{path.relative_to(ROOT)}: broken local link: {raw}")

if errors:
    print("Repository validation failed:")
    for error in errors:
        print(f" - {error}")
    sys.exit(1)

print(f"Repository validation passed: {len(notes)} problem notes, {len(ids)} unique IDs, metadata and local links checked.")
