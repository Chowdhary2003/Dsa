# Trie & Related Patterns — Optimized Study Repository

A compact, pattern-first repository for learning, storing, testing, and revising the seven problems from the supplied Trie archive.

## Repository map

| Path | Purpose |
|---|---|
| `problems/` | Seven study notes: problem, idea, invariant, complexity, pitfalls, and recall prompts |
| `solutions/` | Reusable C++17 implementations, split by pattern |
| `tests/` | Regression tests for the maintained implementations |
| `templates/` | Reusable problem and revision-note templates |
| `original-notes/` | Original uploaded Markdown notes, preserved without intentional edits |
| `LEARNING_PATH.md` | Suggested order for learning the patterns |
| `PATTERN_CHEATSHEET.md` | Quick pattern-selection and invariant reference |
| `REVISION_WORKFLOW.md` | Spaced-revision routine |
| `PROGRESS.md` / `PROGRESS.csv` | Human-readable and spreadsheet-friendly progress trackers |
| `SOLUTION_REVIEW.md` | Audit trail: issues found, fixes, and assumptions |

## Start here

1. Read [`LEARNING_PATH.md`](LEARNING_PATH.md) and follow the suggested sequence.
2. Read a problem note before opening its solution.
3. Try to explain the invariant and complexity without looking.
4. Compile and run the regression tests.
5. Track recall and revision dates in `PROGRESS.md`.

## Build and test

Requirements: a C++17 compiler and CMake 3.16 or newer.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Or compile the test runner directly:

```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 \
    -I solutions tests/smoke_tests.cpp -o smoke_tests
./smoke_tests
```

The solution headers are self-contained and use namespaces to avoid naming collisions. They can be included independently in your own practice files.

## Index

### Trie fundamentals
- [Implement Trie (Prefix Tree)](problems/01-trie-fundamentals/implement-trie.md)
- [Complete String](problems/01-trie-fundamentals/complete-string.md)

### Trie applications
- [Number of Distinct Substrings](problems/02-trie-applications/distinct-substrings.md)
- [Spell Checking Suggestions](problems/02-trie-applications/spell-checking.md)

### Bitwise Trie / XOR
- [Maximum XOR of Two Numbers](problems/03-bitwise-trie/maximum-xor-pair.md)
- [Maximum XOR With a Limit](problems/03-bitwise-trie/maximum-xor-with-limit.md)

### Backtracking
- [Power Set](problems/04-backtracking/power-set.md)

## Scope and conventions

- The maintained code targets **C++17**.
- Trie examples that use 26-way child arrays assume lowercase English letters.
- The two XOR solutions accept non-negative signed 32-bit integers and work over bits `30..0`.
- Spell checking follows the prefix-suggestion behavior inferred from the supplied note; it is not edit-distance spell correction.
- `original-notes/` is retained for provenance and comparison. The maintained solutions and notes are the authoritative learning path in this repository.

## Learning loop

**Understand → derive the invariant → implement from memory → test boundaries → explain complexity → revisit later.**

See [`REVISION_WORKFLOW.md`](REVISION_WORKFLOW.md) for the concrete schedule.
