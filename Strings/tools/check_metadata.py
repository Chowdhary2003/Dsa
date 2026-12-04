#!/usr/bin/env python3
"""Check repository has one note and one C++ source for every indexed problem."""
from pathlib import Path
import csv
import sys

ROOT = Path(__file__).resolve().parents[1]
with (ROOT / "PROGRESS.csv").open(newline="", encoding="utf-8") as f:
    rows = list(csv.DictReader(f))

problems = [p for p in (ROOT / "problems").rglob("*.md") if p.name != "README.md"]
solutions = list((ROOT / "solutions").rglob("*.cpp"))
ids = {r["problem_id"] for r in rows}
note_ids = {p.stem for p in problems}
solution_ids = {p.stem for p in solutions}

errors = []
if len(rows) != 40:
    errors.append(f"Expected 40 progress rows, found {len(rows)}.")
if len(problems) != 40:
    errors.append(f"Expected 40 problem notes, found {len(problems)}.")
if len(solutions) != 40:
    errors.append(f"Expected 40 solution files, found {len(solutions)}.")
if ids != note_ids:
    errors.append(f"Progress/note ID mismatch: {sorted(ids ^ note_ids)}")
if ids != solution_ids:
    errors.append(f"Progress/solution ID mismatch: {sorted(ids ^ solution_ids)}")

if errors:
    print("\n".join(errors))
    sys.exit(1)
print("Repository index check passed: 40 notes, 40 solutions, 40 progress entries.")
