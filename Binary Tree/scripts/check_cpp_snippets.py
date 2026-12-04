#!/usr/bin/env python3
"""Compile candidate fenced C++ snippets independently with g++ -std=c++17."""
from pathlib import Path
import re, subprocess, tempfile, sys
ROOT=Path(__file__).resolve().parents[1]
TOPIC_DIRS=['01-traversals','02-level-order-and-views','03-properties-and-dfs','04-construction-and-transformation','05-advanced-patterns']
blocks=[]
for folder in TOPIC_DIRS:
    for path in sorted((ROOT/folder).glob('*.md')):
        text=path.read_text(encoding='utf-8')
        for n,m in enumerate(re.finditer(r'```([A-Za-z0-9_+-]*)\s*\n(.*?)```', text, re.S),1):
            lang=m.group(1).lower(); code=m.group(2)
            # Include explicitly tagged C++ or untagged blocks that look like C++ source.
            first = next((line.strip() for line in code.splitlines() if line.strip()), '')
            starts_like_prose = bool(re.match(r'^(Given\b|You are given\b|Input:|Output:|Time Complexity:|Space Complexity:|Problem:)', first, re.I))
            looks_cpp = (not starts_like_prose and ('{' in code and ';' in code) and bool(re.search(r'(^\s*#include\b|^\s*(class|struct|template|using)\b|^\s*(?:[\w:<>,*& ]+\s+)?[A-Za-z_]\w*\s*\([^;]*\)\s*\{)', code, re.M)))
            if lang in ('cpp','c++') or (not lang and looks_cpp):
                if not looks_cpp:
                    continue
                blocks.append((path.relative_to(ROOT), n, code))
passed=[]; failed=[]
with tempfile.TemporaryDirectory(prefix='bt-snippets-') as td:
    tdp=Path(td)
    for i,(path,n,code) in enumerate(blocks):
        src=tdp/f'snippet_{i}.cpp'
        src.write_text(code,encoding='utf-8')
        proc=subprocess.run(['g++','-std=c++17','-fsyntax-only',str(src)],capture_output=True,text=True)
        item=(path,n,proc.stderr.strip())
        if proc.returncode==0: passed.append(item)
        else: failed.append(item)
print(f'C++ snippet syntax check: {len(passed)} passed, {len(failed)} need review (of {len(blocks)} candidates)')
for path,n,err in failed:
    first=' | '.join(line.strip() for line in err.splitlines() if line.strip())
    print(f'REVIEW {path} [block {n}]: {first[:260]}')
# Fail only when explicitly requested. Judge-dependent snippets are expected in this collection.
if '--strict' in sys.argv and failed:
    sys.exit(1)
