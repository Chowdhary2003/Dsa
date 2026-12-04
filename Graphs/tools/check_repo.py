#!/usr/bin/env python3
"""Validate Markdown links and basic note structure. No third-party packages."""
from pathlib import Path
import re
import sys

ROOT = Path(__file__).resolve().parents[1]
errors = []
md_files = sorted(ROOT.rglob('*.md'))

for path in md_files:
    text = path.read_text(encoding='utf-8')
    rel = path.relative_to(ROOT)
    fences = re.findall(r'^```([^\n]*)\n(.*?)^```\s*$', text, re.M | re.S)
    fence_count = len(re.findall(r'^```', text, re.M))
    if fence_count % 2:
        errors.append(f'{rel}: unmatched Markdown code fence')
    for lang, body in fences:
        if lang.strip() == 'cpp' and not body.strip():
            errors.append(f'{rel}: empty C++ code block')
    # Strip fenced code first so C++ lambdas such as [&](int) are not mistaken for links.
    prose = re.sub(r'^```[^\n]*\n.*?^```\s*$', '', text, flags=re.M | re.S)
    # Check ordinary relative Markdown links; ignore URL, anchor-only, and mailto links.
    for target in re.findall(r'\[[^\]]*\]\(([^)]+)\)', prose):
        target = target.strip().split()[0].strip('<>')
        if not target or re.match(r'^(https?://|mailto:|#)', target):
            continue
        target = target.split('#', 1)[0]
        if not target:
            continue
        resolved = (path.parent / target).resolve()
        if not resolved.exists():
            errors.append(f'{rel}: broken link -> {target}')

if not (ROOT / 'README.md').exists():
    errors.append('README.md missing')
if not (ROOT / 'PROBLEM_INDEX.md').exists():
    errors.append('PROBLEM_INDEX.md missing')

if errors:
    print('Repository check: FAILED')
    for e in errors:
        print(' -', e)
    sys.exit(1)

print(f'Repository check: OK ({len(md_files)} Markdown files; relative links and code fences valid)')
