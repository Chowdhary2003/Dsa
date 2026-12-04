#!/usr/bin/env python3
"""Dependency-free structural and preservation audit for the BST notes."""
from pathlib import Path
from urllib.parse import unquote
import hashlib, json, re, sys

ROOT = Path(__file__).resolve().parents[1]
manifest_path = ROOT / "SOURCE_MANIFEST.json"
errors = []
manifest = json.loads(manifest_path.read_text(encoding="utf-8"))
files = manifest["files"]

# Inventory and exact byte-preservation checks.
for item in files:
    path = ROOT / item["path"]
    if not path.is_file():
        errors.append(f"Missing source note: {item['path']}")
        continue
    digest = hashlib.sha256(path.read_bytes()).hexdigest()
    if digest != item["sha256"]:
        errors.append(f"Source note changed: {item['path']}")

if len(files) != manifest.get("source_problem_notes"):
    errors.append("Manifest note count does not match its file list")

# Every local Markdown link in repository markdown must resolve.
md_files = list(ROOT.rglob("*.md"))
link_re = re.compile(r'(?<!!)\[[^\]]*\]\(([^)]+)\)')
for md in md_files:
    text = md.read_text(encoding="utf-8", errors="replace")
    # Fenced code blocks must be balanced; ignore code while checking links.
    if len(re.findall(r"^```", text, flags=re.M)) % 2:
        errors.append(f"Unbalanced fenced code block: {md.relative_to(ROOT)}")
    if md.relative_to(ROOT).as_posix() == "archive/ORIGINAL_README.md":
        continue  # Historical index: its links intentionally point to the old flat layout.
    prose = re.sub(r"^```.*?^```\s*", "", text, flags=re.M | re.S)
    for raw in link_re.findall(prose):
        target = unquote(raw.strip().split()[0].strip("<>"))
        if not target or target.startswith(("http://", "https://", "mailto:", "#")):
            continue
        target = target.split("#", 1)[0]
        if not target:
            continue
        resolved = (md.parent / target).resolve()
        try:
            resolved.relative_to(ROOT.resolve())
        except ValueError:
            errors.append(f"Link escapes repository: {md.relative_to(ROOT)} -> {raw}")
            continue
        if not resolved.exists():
            errors.append(f"Broken local link: {md.relative_to(ROOT)} -> {raw}")

# Tracker must cover every preserved note path exactly once.
import csv
tracker = list(csv.DictReader((ROOT / "REVISION_TRACKER.csv").open(encoding="utf-8")))
manifest_paths = {item["path"] for item in files}
tracker_paths = [row["path"] for row in tracker]
if len(tracker_paths) != len(set(tracker_paths)):
    errors.append("Revision tracker contains duplicate paths")
if set(tracker_paths) != manifest_paths:
    errors.append("Revision tracker does not cover the preserved problem notes exactly")

if errors:
    print("AUDIT FAILED")
    for error in errors:
        print(f"- {error}")
    sys.exit(1)

print("AUDIT PASSED")
print(f"- Preserved notes: {len(files)}")
print(f"- Markdown files checked: {len(md_files)}")
print(f"- Revision tracker rows: {len(tracker)}")
print("- Source SHA-256 checks: passed")
print("- Local Markdown links: passed")
print("- Fenced code blocks: balanced")
