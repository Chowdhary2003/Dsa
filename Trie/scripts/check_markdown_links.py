#!/usr/bin/env python3
"""Check relative Markdown links, including link paths containing parentheses."""
from pathlib import Path
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]

def link_targets(text: str):
    marker = "]("
    cursor = 0

    while True:
        marker_pos = text.find(marker, cursor)
        if marker_pos == -1:
            return

        # Ignore image links. A normal link has no '!' directly before '['.
        if marker_pos > 0 and text[marker_pos - 1] == "!":
            cursor = marker_pos + len(marker)
            continue

        start = marker_pos + len(marker)
        depth = 1
        index = start
        while index < len(text) and depth:
            char = text[index]
            if char == "(":
                depth += 1
            elif char == ")":
                depth -= 1
            index += 1

        if depth == 0:
            target = text[start:index - 1].strip()
            if target.startswith("<") and ">" in target:
                target = target[1:target.find(">")]
            else:
                # Optional Markdown titles follow the destination after whitespace.
                # Local paths in this repository may themselves contain spaces.
                if target.startswith(("http://", "https://", "mailto:")):
                    target = target.split()[0]
            yield target

        cursor = index

def main() -> int:
    broken = []
    checked = 0

    for markdown in ROOT.rglob("*.md"):
        if any(part in {"build", ".git"} for part in markdown.parts):
            continue

        text = markdown.read_text(encoding="utf-8")
        for target in link_targets(text):
            if not target or target.startswith(("http://", "https://", "mailto:", "#")):
                continue

            path_part = unquote(target.split("#", 1)[0])
            if not path_part:
                continue

            checked += 1
            destination = (markdown.parent / path_part).resolve()
            if not destination.exists():
                broken.append((markdown.relative_to(ROOT), target))

    if broken:
        for source, target in broken:
            print(f"BROKEN: {source} -> {target}")
        print(f"{len(broken)} broken link(s), {checked} local link(s) checked.")
        return 1

    print(f"All {checked} local Markdown links are valid.")
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
