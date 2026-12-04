# Pattern playbook

Use this as a recognition guide. A pattern is a hypothesis to test against constraints—not a label to apply blindly.

## Two pointers

**Clues:** sorted input, pair/triplet constraints, two ends of a sequence, in-place compaction, or a need to avoid nested scans.

**Core idea:** maintain two indices whose movement eliminates a region that cannot contain a better or valid answer.

**Questions to ask:** What ordering property makes moving one pointer safe? Are duplicates required to be skipped? Can the pointers cross?

**Practice:** [Two Pointers and Partitioning](../02_two_pointers_and_partitioning/README.md), especially 3Sum, 4Sum, Remove Duplicates, and Trapping Rain Water.

## Sliding window

**Clues:** a contiguous substring/subarray and a condition that can be maintained while expanding or shrinking a range.

**Core idea:** update the window incrementally instead of recomputing every candidate range.

**Questions to ask:** Is the validity condition monotonic as the window expands? When must the left edge move? Can negative values break a sum-based shrink rule?

**Practice:** [Sliding Window](../03_sliding_window/README.md).

## Prefix sums and hash maps

**Clues:** many subarray-sum queries, count of ranges meeting a condition, equal-frequency prefixes, or a need to remember the earliest/frequent occurrence of a state.

**Core idea:** express a range using the difference between two prefix states; use a map when the needed prior state is not directly addressable.

**Questions to ask:** Should the map store counts, earliest indices, or latest indices? Is the empty prefix seeded? Are values allowed to be negative? Does the key need a wider integer type?

**Practice:** [Prefix Sums and Hashing](../04_prefix_sums_and_hashing/README.md), especially Subarray Sum Equals K, Longest Subarray Zero Sum, and Count Subarrays with XOR K.

## Binary search on a monotonic answer

**Clues:** minimize the maximum, maximize the minimum, or find the smallest/largest feasible parameter; a candidate answer can be checked by a yes/no function.

**Core idea:** define `feasible(x)` and prove it is monotonic before binary searching the answer space.

**Questions to ask:** Is the predicate monotonic? What are guaranteed lower and upper bounds? Does `true` move left or right? Is the answer inclusive?

**Practice:** [Binary Search](../05_binary_search/README.md), especially Koko Eating Bananas, Capacity to Ship, Allocate Books, and Aggressive Cows.

## Sorting and merge-based counting

**Clues:** order is missing but can simplify the task; count inversions/reverse pairs; process elements in sorted order; construct the next permutation.

**Core idea:** sort once to expose adjacency/order, or use merge-sort structure to count cross-half relationships efficiently.

**Questions to ask:** Is sorting allowed to mutate the input? Does the problem require original indices? Can equal values create duplicate answers?

**Practice:** [Sorting and Ordering](../06_sorting_and_ordering/README.md).

## Greedy and intervals

**Clues:** intervals, scheduling, one-pass decisions, or a choice that can be justified as safe for an optimal solution.

**Core idea:** make a locally justified choice while maintaining a proof that it does not block an optimal solution.

**Questions to ask:** What is the exchange argument or invariant? Does endpoint equality count as overlap? Does the problem define touching intervals as compatible?

**Practice:** [Greedy and Intervals](../07_greedy_and_intervals/README.md).

## Dynamic programming and backtracking

**Clues:** overlapping subproblems, choices that lead to repeated states, counting/optimizing over combinations, or the need to enumerate valid constructions.

**Core idea:** define state, transition, base case, and evaluation order (DP); or define decision choices and prune invalid paths (backtracking).

**Questions to ask:** What information from the past is sufficient? Is the state one-dimensional or multidimensional? Can the answer be built bottom-up? Are repeated values causing duplicate combinations?

**Practice:** [Dynamic Programming and Backtracking](../08_dynamic_programming_and_backtracking/README.md).

## Monotonic stack

**Clues:** next greater/smaller element, nearest boundary, span, or a range of elements dominated by a later item.

**Core idea:** keep unresolved candidates in an order; pop elements once they can no longer be answers.

**Questions to ask:** Strict or non-strict comparison? What happens to remaining stack items? Is each item pushed and popped at most once?

**Practice:** [Stacks and Monotonic Stack](../10_stacks_and_monotonic_stack/README.md).

## Matrix traversal

**Clues:** row/column boundaries, layer-by-layer traversal, neighbor checks, or in-place transformations.

**Core idea:** state the valid row/column range explicitly and update boundaries only after completing a layer or direction.

**Questions to ask:** Empty matrix? Ragged input? One row/column? Are coordinates zero-based? Can the transformation be done in-place?

**Practice:** [Matrices and 2D Arrays](../09_matrices_and_2d_arrays/README.md).
