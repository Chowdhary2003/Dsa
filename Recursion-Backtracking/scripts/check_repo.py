#!/usr/bin/env python3
"""Validate repository metadata, Markdown fences, and local links."""
from pathlib import Path
import re
import sys
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[1]
PROBLEMS = ROOT / "problems"
REQUIRED_FIELDS = ("title", "topic", "tags", "language", "review_status", "code_status")


def fail(errors, message):
    errors.append(message)


def check_note(path, errors):
    text = path.read_text(encoding="utf-8")
    rel = path.relative_to(ROOT)
    if not text.startswith("---\n"):
        fail(errors, f"{rel}: missing YAML front matter")
    else:
        end = text.find("\n---\n", 4)
        if end < 0:
            fail(errors, f"{rel}: unterminated YAML front matter")
        else:
            front = text[4:end]
            for field in REQUIRED_FIELDS:
                if not re.search(rf"^{re.escape(field)}:\s*\S", front, re.M):
                    fail(errors, f"{rel}: missing or empty front-matter field '{field}'")
    if not re.search(r"^#\s+.+", text, re.M):
        fail(errors, f"{rel}: missing H1 title")
    fence_lines = re.findall(r"^\s*(```+|~~~+)", text, re.M)
    # Markdown fences must be paired; preserve fence type and minimum opening length.
    open_fence = None
    for line_no, line in enumerate(text.splitlines(), 1):
        m = re.match(r"^\s*(```+|~~~+)(.*)$", line)
        if not m:
            continue
        marker, rest = m.group(1), m.group(2)
        if open_fence is None:
            open_fence = (marker[0], len(marker), line_no)
        elif marker[0] == open_fence[0] and len(marker) >= open_fence[1] and not rest.strip():
            open_fence = None
    if open_fence:
        fail(errors, f"{rel}: unclosed code fence opened on line {open_fence[2]}")


def check_links(markdown_files, errors):
    link_re = re.compile(r"!?(?:\[[^\]]*\])\(([^)]+)\)")
    for path in markdown_files:
        text = path.read_text(encoding="utf-8")
        # Ignore fenced code: bracket syntax inside C++ examples is not a Markdown link.
        text = re.sub(r"(?ms)^\s*(```+|~~~+).*?^\s*\1\s*$", "", text)
        for target in link_re.findall(text):
            target = target.strip().split()[0].strip("<>")
            parts = urlsplit(target)
            if parts.scheme or parts.netloc or not parts.path:
                continue
            local = (path.parent / unquote(parts.path)).resolve()
            if not local.exists():
                fail(errors, f"{path.relative_to(ROOT)}: broken local link '{target}'")


def main():
    errors = []
    if not PROBLEMS.exists():
        print("ERROR: problems/ directory is missing")
        return 1
    notes = sorted(PROBLEMS.rglob("*.md"))
    if not notes:
        fail(errors, "no problem notes found under problems/")
    for path in notes:
        check_note(path, errors)
    markdown_files = sorted(ROOT.rglob("*.md"))
    check_links(markdown_files, errors)
    if errors:
        print("Repository checks failed:")
        for error in errors:
            print(f"- {error}")
        return 1
    print(f"Repository checks passed: {len(notes)} problem notes; metadata, fences, and local links are valid.")
    print("Note: C++ snippets are not compiled or algorithmically tested by this checker.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
