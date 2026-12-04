#!/usr/bin/env python3
"""Lightweight repository checks: Markdown code fences and local links."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
errors = []
markdown_files = sorted(ROOT.rglob('*.md'))

for path in markdown_files:
    text = path.read_text(encoding='utf-8')
    if text.count('```') % 2:
        errors.append(f'{path.relative_to(ROOT)}: unmatched fenced code block')
    for target in re.findall(r'\[[^\]]*\]\(([^)]+)\)', text):
        if target.startswith(('http://', 'https://', 'mailto:', '#')):
            continue
        target_path = (path.parent / target.split('#', 1)[0]).resolve()
        if not target_path.exists():
            errors.append(f'{path.relative_to(ROOT)}: broken local link: {target}')

solution_files = sorted((ROOT / 'solutions').glob('*.hpp'))
if len(solution_files) != 19:
    errors.append(f'expected 19 solution headers, found {len(solution_files)}')
if len(markdown_files) < 20:
    errors.append(f'expected problem and documentation Markdown files, found {len(markdown_files)}')

if errors:
    print('\n'.join(errors))
    sys.exit(1)
print(f'OK: {len(markdown_files)} Markdown files, {len(solution_files)} solution headers, local links and code fences checked.')
