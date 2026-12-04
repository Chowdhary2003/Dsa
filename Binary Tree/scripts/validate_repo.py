#!/usr/bin/env python3
"""Validate the Binary Tree repository structure and local Markdown links."""
from pathlib import Path
import re, sys
from urllib.parse import unquote

ROOT = Path(__file__).resolve().parents[1]
TOPIC_DIRS = [
    '01-traversals', '02-level-order-and-views', '03-properties-and-dfs',
    '04-construction-and-transformation', '05-advanced-patterns'
]
errors=[]
notes=[]
for folder in TOPIC_DIRS:
    d=ROOT/folder
    if not d.is_dir():
        errors.append(f'Missing topic folder: {folder}')
        continue
    notes.extend(sorted(d.glob('*.md')))
if len(notes) != 39:
    errors.append(f'Expected 39 problem notes, found {len(notes)}')
for p in notes:
    text=p.read_text(encoding='utf-8')
    if '## Active recall' not in text:
        errors.append(f'Missing active-recall section: {p.relative_to(ROOT)}')
    if '## Original problem note and solution' not in text:
        errors.append(f'Missing preserved-source section: {p.relative_to(ROOT)}')

# Check local Markdown links in every Markdown file, outside fenced code blocks.
for p in ROOT.rglob('*.md'):
    text=p.read_text(encoding='utf-8')
    prose = re.sub(r'```.*?```', '', text, flags=re.S)
    for target in re.findall(r'\[[^\]]*\]\(([^)]+)\)', prose):
        target=target.split('#',1)[0]
        if not target or re.match(r'^[a-z]+://', target, re.I):
            continue
        resolved=(p.parent/unquote(target)).resolve()
        if not resolved.exists():
            errors.append(f'Broken link in {p.relative_to(ROOT)}: {target}')
for required in ['README.md','INDEX.md','ROADMAP.md','PROGRESS.md','REVISION.md','CODE_REVIEW.md','SNIPPET-CHECK.md','CONTRIBUTING.md','CHANGELOG.md']:
    if not (ROOT/required).is_file():
        errors.append(f'Missing required file: {required}')
if not (ROOT/'archive/source-original.zip').is_file():
    errors.append('Missing original source archive')
if errors:
    print('Repository validation: FAILED')
    for e in errors: print(f' - {e}')
    sys.exit(1)
print(f'Repository validation: OK ({len(notes)} problem notes across {len(TOPIC_DIRS)} topic folders)')
