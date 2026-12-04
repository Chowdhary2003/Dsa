# Linked List DSA Repository

A structured C++ reference for storing, understanding, practising and revising linked-list problems.

> **Scope:** This repository contains linked-list notes only. The snippets remain judge-style examples; they may rely on platform-provided `Node`/`ListNode` definitions or constraints.

## Start here

1. Follow the [study roadmap](STUDY-ROADMAP.md) in order instead of opening problems randomly.
2. Use the [pattern cheat sheet](PATTERN-CHEATSHEET.md) to recognise the technique behind a problem.
3. Test yourself with the [revision cards](REVISION-CARDS.md), then record attempts in [progress](PROGRESS.md).
4. Use the [revision system](REVISION-SYSTEM.md) to schedule repeat attempts.

## Repository map

- [Foundations](01-foundations/README.md) — 6 notes. Build, traverse, search and perform basic list operations.
- [Pointer Techniques](02-pointer-techniques/README.md) — 10 notes. Use fast/slow pointers, pointer gaps and cycle invariants.
- [Reversal and Reordering](03-reversal-and-reordering/README.md) — 7 notes. Reverse, rotate, partition and rearrange nodes in place.
- [Sorting and Merging](04-sorting-and-merging/README.md) — 4 notes. Merge sorted chains and sort linked lists efficiently.
- [Doubly and Multilevel Lists](05-doubly-and-multilevel/README.md) — 8 notes. Maintain `prev` links and work with child/multilevel structures.
- [Advanced Patterns](06-advanced-patterns/README.md) — 7 notes. Solve arithmetic, random-pointer copying, custom grouping and cache design.

## Learning and maintenance resources

- [Study roadmap](STUDY-ROADMAP.md) — prerequisite-aware sequence.
- [Pattern cheat sheet](PATTERN-CHEATSHEET.md) — technique triggers and invariants.
- [Revision cards](REVISION-CARDS.md) — compact recall prompts and edge cases.
- [Revision system](REVISION-SYSTEM.md) — spaced repetition workflow.
- [Progress tracker](PROGRESS.md) — mark learning, recall and re-solving.
- [Problem manifest](MANIFEST.md) — one searchable catalogue of all 42 notes.
- [Code review notes](CODE-REVIEW.md) — known caveats, duplicates and validation limits.
- [Contribution guide](CONTRIBUTING.md) and [problem template](templates/PROBLEM-TEMPLATE.md).
- [Repository validator](tools/validate_repo.py) — check metadata, links and Markdown fences.
- [Smoke tests](tests/README.md) — compile and run the examples updated in this upgrade.

## Recommended problem-solving loop

**Understand → derive → implement → test → explain → revisit.** For each problem, write down the pointer invariant before coding. Trace a small example by hand, then test empty/single-node and boundary cases. On later reviews, try to reproduce the core idea and implementation without opening the solution.

## Notes about solution quality

- Problem files use stable kebab-case IDs; the human-readable title lives in frontmatter and indexes.
- Difficulty labels and pattern tags are editorial aids, not platform ratings.
- `needs-local-validation` means a snippet has not been compiled in a single unified harness; signatures and node definitions vary by judge.
- Similar source notes are retained where useful, but their overlap is documented in [Code review notes](CODE-REVIEW.md).
- No external libraries or build tools are required for the repository validator; solutions themselves use standard C++ or judge-provided types.

## Repository size

**42 problem notes** across **6 learning sections**.
