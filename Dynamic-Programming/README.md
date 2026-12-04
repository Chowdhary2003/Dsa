# Dynamic Programming — Problem Library

A structured C++17 study repository built from **72 original problem notes**. It separates explanations from reusable judge-style implementations and groups the problems by recurring technique.

## What is here

- **72 preserved problem notes** under `problem-notes/`.
- **72 extracted C++ implementations** under `solutions/`.
- Learning roadmap, pattern reference, problem index, revision guide, and progress tracker under `docs/`.
- A reusable problem-note template under `templates/`.
- A compiler-based syntax checker under `tools/`.

The original note content is retained in each problem page. For the two notes containing multiple C++ implementations, the final C++ block is selected for the standalone reference file; all versions remain in the note itself.

## Start here

1. Read [`docs/LEARNING-ROADMAP.md`](docs/LEARNING-ROADMAP.md).
2. Learn the recurring state patterns in [`docs/DP-PATTERNS.md`](docs/DP-PATTERNS.md).
3. Open the [problem index](docs/PROBLEM-INDEX.md) and work in sequence.
4. Use [`docs/REVISION-GUIDE.md`](docs/REVISION-GUIDE.md) and [`docs/PROGRESS.md`](docs/PROGRESS.md) to revisit problems.

## Problem families

### One-dimensional DP and linear state

Build answers along a line or prefix; often only a few previous states are needed.

**9 problems** · [Browse notes](problem-notes/01-one-dimensional-dp/) · [Browse solutions](solutions/01-one-dimensional-dp/)

### Knapsack, subset sum, and partition DP

Track capacity, sum, or target as a state dimension; loop direction distinguishes 0/1 from unbounded choices.

**9 problems** · [Browse notes](problem-notes/02-knapsack-and-partition/) · [Browse solutions](solutions/02-knapsack-and-partition/)

### LIS and sequence DP

Choose compatible earlier elements, often after sorting or transforming the input into a longest-increasing-subsequence problem.

**8 problems** · [Browse notes](problem-notes/03-lis-and-sequence-dp/) · [Browse solutions](solutions/03-lis-and-sequence-dp/)

### String DP and subsequence DP

Use prefixes or index pairs to reason about common subsequences, edits, matches, and valid segmentations.

**14 problems** · [Browse notes](problem-notes/04-string-dp/) · [Browse solutions](solutions/04-string-dp/)

### Grid and matrix DP

Define a state by a cell (and sometimes multiple agents); transitions usually come from a small set of neighboring cells.

**9 problems** · [Browse notes](problem-notes/05-grid-and-matrix-dp/) · [Browse solutions](solutions/05-grid-and-matrix-dp/)

### Interval, range, and counting DP

Solve a range by trying a split, final operation, or root; fill shorter intervals before longer ones.

**10 problems** · [Browse notes](problem-notes/06-interval-and-counting-dp/) · [Browse solutions](solutions/06-interval-and-counting-dp/)

### Stock DP and state machines

Model holding, not holding, completed transactions, cooldown, or fee as explicit states.

**6 problems** · [Browse notes](problem-notes/07-stock-state-machines/) · [Browse solutions](solutions/07-stock-state-machines/)

### Scheduling, greedy, graph search, and parsing

A mixed family: weighted interval scheduling uses DP; cookie selection, fractional knapsack, job sequencing, and minimum jumps use greedy reasoning; the knight problem uses BFS; Boolean expressions use recursive parsing.

**7 problems** · [Browse notes](problem-notes/08-adjacent-greedy-graph-and-parsing/) · [Browse solutions](solutions/08-adjacent-greedy-graph-and-parsing/)

### Adjacent algorithms: greedy, graph search, scheduling, and parsing

This group is intentionally labeled as adjacent rather than pure DP. It contains greedy selection, BFS, scheduling, and recursive parsing patterns that often appear in the same interview-preparation collections.

## Compile-check the snippets

Requirements: Python 3 and a C++17 compiler (`g++` or `clang++`). From the repository root:

```bash
python3 tools/check_solutions.py
```

The checker compiles all 72 snippets together in isolated namespaces. This is a **syntax/compatibility smoke test**, not a proof of algorithmic correctness and not a replacement for problem-specific runtime tests.

## Repository layout

```text
problem-notes/   # original notes, grouped by technique family
solutions/       # one canonical C++ source per problem
 docs/           # roadmap, patterns, index, revision, progress
 templates/      # reusable problem-note template
 tools/          # local validation scripts
```

## Conventions

- Target language: C++17.
- Solution files are judge-style snippets; they may expose a `Solution` class or a free function and do not necessarily contain `main()`.
- The matching problem note remains the source of problem statement and examples.
- When a note includes multiple approaches, consult the note for alternatives and use the standalone reference as the default starting point.
- Add new problems with the template and update the index/progress tracker.

## Scope and accuracy note

The archive is a broad interview-preparation collection, not every entry is strictly a DP problem. The adjacent-algorithms category keeps those useful notes without mislabeling them. Complexity statements and implementations in the source notes have been preserved; review each problem's constraints before relying on a snippet in production.
