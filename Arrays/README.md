# DSA Arrays — C++ Problem Library

A structured, revision-friendly library of array and array-adjacent DSA problems. The original problem material, C++ snippets, examples, and embedded image references are retained; repository navigation and study tooling have been added around them.

## At a glance

- **145 problem notes** across **11 topic areas**.
- **C++-first**: original solution snippets remain inside their Markdown notes.
- **Revision-ready**: CSV tracker, spaced-repetition workflow, pattern playbook, and mistake log.
- **Maintainable**: reusable problem template, standard-library-only audit script, and a GitHub Actions check on pushes and pull requests.

## Topic map

| Topic | Notes | Focus |
|---|---:|---|
| [Array fundamentals](./01_fundamentals/README.md) | 21 | Traversal, basic transformations, simple lookups, and foundational array properties. |
| [Two pointers and partitioning](./02_two_pointers_and_partitioning/README.md) | 24 | Opposing pointers, same-direction pointers, in-place partitioning, and sorted-array pairing. |
| [Sliding window and contiguous windows](./03_sliding_window/README.md) | 5 | Window expansion/shrinkage and counting or optimizing contiguous subarrays. |
| [Prefix sums and hashing](./04_prefix_sums_and_hashing/README.md) | 17 | Prefix-state lookup, frequency maps, prefix/suffix products, and hash-based counting. |
| [Binary search and search on answer](./05_binary_search/README.md) | 28 | Search in sorted spaces, rotated arrays, matrices, and monotonic answer spaces. |
| [Sorting, ordering and permutations](./06_sorting_and_ordering/README.md) | 14 | Elementary sorting, merge-based counting, permutation generation, and order-based problems. |
| [Greedy algorithms and intervals](./07_greedy_and_intervals/README.md) | 7 | Local-choice strategies, interval processing, scheduling, and one-pass optimization. |
| [Dynamic programming and backtracking](./08_dynamic_programming_and_backtracking/README.md) | 7 | State-based optimization, recurrence relations, and combinatorial search. |
| [Matrices and 2D arrays](./09_matrices_and_2d_arrays/README.md) | 13 | Matrix traversal, transformation, neighborhood processing, and 2D search. |
| [Stacks and monotonic stacks](./10_stacks_and_monotonic_stack/README.md) | 3 | Stack-based array implementations and next-greater/span patterns. |
| [Advanced structures and mathematical routines](./11_advanced_structures_and_math/README.md) | 6 | Specialized data structures, hashing at scale, bit/math utilities, and numerical routines. |

## Recommended workflow

1. **Learn:** open a topic index, read the statement, identify constraints, and attempt the problem before opening the solution.
2. **Understand:** write the pattern, invariant, correctness argument, complexity, and edge cases in your own words.
3. **Rebuild:** close the note and implement the solution from memory; compile and test it in your preferred C++ environment.
4. **Revise:** update `study/REVISION_TRACKER.csv` and follow the intervals in [`study/REVISION_SYSTEM.md`](study/REVISION_SYSTEM.md).
5. **Improve:** capture failed cases and misconceptions in [`study/MISTAKE_LOG.md`](study/MISTAKE_LOG.md).

## Repository structure

```text
01_fundamentals/                         Basic array operations
02_two_pointers_and_partitioning/        Pointer and in-place patterns
03_sliding_window/                       Contiguous-window patterns
04_prefix_sums_and_hashing/              Prefix state and frequency maps
05_binary_search/                        Sorted search and answer-space search
06_sorting_and_ordering/                 Sorting and permutations
07_greedy_and_intervals/                 Greedy choices and interval problems
08_dynamic_programming_and_backtracking/ DP and combinatorial search
09_matrices_and_2d_arrays/               2D traversal and transformations
10_stacks_and_monotonic_stack/            Stack patterns
11_advanced_structures_and_math/         Specialized structures and math
study/                                   Roadmap, revision, audit, mistakes
templates/                               Reusable note template
scripts/                                 Repository quality checks
```

## Key study files

- [Learning roadmap](study/LEARNING_ROADMAP.md)
- [Pattern playbook](study/PATTERN_PLAYBOOK.md)
- [Revision system](study/REVISION_SYSTEM.md)
- [Revision tracker (CSV)](study/REVISION_TRACKER.csv)
- [Mistake log](study/MISTAKE_LOG.md)
- [Content audit](study/CONTENT_AUDIT.md)
- [Problem template](templates/PROBLEM_TEMPLATE.md)
- [Contributing guide](CONTRIBUTING.md)

## Important notes

- `review_status: unassessed` means the repository does not assume your mastery level. Update it as you work.
- `content_status: solution-only` marks source captures that still need a confirmed problem statement and learning explanation. Do not infer missing constraints from the function name alone.
- Complexity statements and solutions are preserved as supplied; they have **not** all been independently verified. Validate them while revising.
- Some notes overlap. The content audit identifies candidates to compare before merging; they are intentionally retained to avoid losing variants or constraints.

## Run the repository audit

From the repository root:

```bash
python scripts/audit_repository.py
```

The audit checks note metadata, fenced code blocks, and internal Markdown links. It does not prove that a solution is algorithmically correct.
