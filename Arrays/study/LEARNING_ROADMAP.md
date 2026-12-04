# Learning roadmap

Use the topic order below as a suggested progression, not a rigid prerequisite graph. Revisit earlier topics whenever a later problem exposes a gap.

## Phase 1 — Build array fluency

Start with [Array fundamentals](../01_fundamentals/README.md). Be comfortable with indexing, traversal, in-place updates, edge cases, and basic complexity analysis.

**Exit check:** solve a basic traversal or transformation problem from a blank editor and explain empty, singleton, duplicate, and boundary cases.

## Phase 2 — Learn reusable linear-time patterns

Study [Two pointers](../02_two_pointers_and_partitioning/README.md), [Sliding window](../03_sliding_window/README.md), and [Prefix sums and hashing](../04_prefix_sums_and_hashing/README.md).

**Exit check:** given an unfamiliar problem, explain why it is (or is not) a two-pointer, window, or prefix-state problem before coding.

## Phase 3 — Search and ordering

Study [Binary search](../05_binary_search/README.md) and [Sorting and ordering](../06_sorting_and_ordering/README.md). Pay special attention to sorted-input assumptions, monotonic predicates, duplicate handling, and off-by-one boundaries.

**Exit check:** derive the loop invariant and termination condition for a binary search variant without memorizing a code template.

## Phase 4 — Combine techniques

Study [Greedy and intervals](../07_greedy_and_intervals/README.md), [Dynamic programming and backtracking](../08_dynamic_programming_and_backtracking/README.md), [Matrices](../09_matrices_and_2d_arrays/README.md), [Stacks](../10_stacks_and_monotonic_stack/README.md), and [Advanced structures and math](../11_advanced_structures_and_math/README.md).

**Exit check:** state the chosen pattern, alternatives considered, proof idea, complexity, and at least three edge cases before checking the saved implementation.

## A repeatable session

1. Pick one unassessed or due problem from `REVISION_TRACKER.csv`.
2. Spend 5–10 minutes understanding the statement and writing constraints/examples in your own words.
3. Attempt the problem closed-book. Set a time limit appropriate to difficulty; do not use the saved code as the first step.
4. Compare your approach with the note. Record the key difference, not just “wrong answer”.
5. Re-implement and test. Update status, confidence, attempt count, and next review date.
6. Add any reusable insight or recurring bug to the pattern playbook or mistake log.

## Progress principle

Measure progress by **independent recall and explanation**, not by the number of notes opened or solutions read. A problem is mastered only when you can reproduce the approach, justify it, and handle edge cases without relying on the stored code.
