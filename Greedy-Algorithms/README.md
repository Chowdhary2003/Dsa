# Greedy Algorithms — Learning & Revision Repository

A compact, pattern-first repository for **storing, understanding, implementing, and revising** greedy algorithms in C++17.

> **Repository scope:** 18 original problem notes are preserved and upgraded. Sixteen are grouped into the core greedy study path. Two adjacent topics are retained under `90-Related-Not-Greedy/` so they remain easy to find without confusing them with greedy algorithms.

## Start here

1. Read [The Greedy Framework](./GREEDY_FRAMEWORK.md) before memorizing individual solutions.
2. Use the [Pattern Selector](./PATTERN_SELECTOR.md) to recognize the right family of greedy technique.
3. Follow the [Study Roadmap](./STUDY_ROADMAP.md) in order.
4. Track recall and spaced repetition in the [Revision System](./REVISION_SYSTEM.md).
5. Find every problem in the [Problem Index](./PROBLEM_INDEX.md) or scan the [Quick Reference](./QUICK_REFERENCE.md).

## Repository map

| Folder | What it contains |
|---|---|
| `01-Activity-Selection/` | Select the largest compatible set; earliest-finish-time reasoning |
| `02-Interval-Processing/` | Insert and merge sorted/unsorted intervals |
| `03-Jump-and-Circular-Route/` | Reachability frontiers, minimum jumps, circular gas route |
| `04-Scheduling-and-Deadlines/` | Unit-time job deadlines and railway platform sweep line |
| `05-Allocation-and-Resources/` | Knapsack density, matching, candy allocation, change |
| `06-Greedy-Validation-and-Settlement/` | Parenthesis range tracking and cash-flow settlement |
| `90-Related-Not-Greedy/` | Next permutation and unbounded coin-change DP |

## What each problem note contains

- The source problem statement, or an explicit source-gap label where the original statement was absent.
- The pattern and core idea.
- A short correctness argument.
- Time and space complexity.
- Assumptions, edge cases, and common mistakes.
- A C++17 implementation.
- Original examples where supplied.
- Active-recall prompts and a personal revision checklist.

## Repository checks

Run the internal-link and note-structure checker:

```bash
python3 tools/check_repository.py
```

Compile every C++17 snippet for syntax:

```bash
python3 tools/check_repository.py --compile
```

Compilation checks are syntax checks only. They do not prove algorithmic correctness or replace platform-specific judge tests.

## Study rule

Do not measure progress by how many solutions you have read. A problem is revised only when you can:

1. identify its pattern from the problem statement;
2. state the greedy choice and invariant;
3. justify why the choice is safe;
4. implement it without looking;
5. explain complexity and test boundary cases.

See [CONTRIBUTING.md](./CONTRIBUTING.md) before adding a new note.
