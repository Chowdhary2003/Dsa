# Study Roadmap

Use this as a learning sequence, not a deadline. Move forward only after you can explain the invariant and reproduce the core operation without copying.

## Phase 1 — Heap foundations

1. [Min heap implementation](./01-heap-fundamentals/min-heap-implementation.md) — array indexing, sift-up, sift-down, empty behavior.
2. [Implement Max Heap](./01-heap-fundamentals/implement-max-heap.md) — API design, extract, change-key.
3. [Implement a priority queue](./01-heap-fundamentals/implement-priority-queue.md) — push/pop mechanics and interface trade-offs.
4. [Convert Min-Heap to Max-Heap](./01-heap-fundamentals/min-heap-to-max-heap.md) — bottom-up heap construction.

**Exit check:** Write parent/left/right index formulas from memory and explain why bottom-up heapify is O(n).

## Phase 2 — Top-k and selection

5. [Kth Largest Element in an Array](./02-top-k-and-selection/kth-largest-element-in-array.md) — bounded min-heap.
6. [Kth smallest & largest element](./02-top-k-and-selection/kth-smallest-largest-quickselect.md) — partition-based selection.
7. [Top K Frequent Elements](./02-top-k-and-selection/top-k-frequent-elements.md) — frequency map + bounded heap.
8. [K Closest Points to Origin](./02-top-k-and-selection/k-closest-points.md) — bounded max-heap and squared distance.
9. [Kth largest subarray sum](./02-top-k-and-selection/kth-largest-subarray-sum.md) — enumerate candidates while retaining k best.
10. [Maximum Sum Combination](./02-top-k-and-selection/maximum-sum-combinations.md) — best-first search over an index grid.

**Exit check:** Given a request for kth largest, top-k frequent, or k closest, justify the heap direction and what item must stay at the root.

## Phase 3 — K-way merge and aggregation

11. [Merge K Sorted Arrays](./03-k-way-merge-and-aggregation/merge-k-sorted-arrays.md) — one active head per input stream.
12. [Merge k Sorted Lists](./03-k-way-merge-and-aggregation/merge-k-sorted-lists.md) — same pattern over linked nodes.
13. [Connect N Ropes With Minimum Cost](./03-k-way-merge-and-aggregation/connect-n-ropes-minimum-cost.md) — repeatedly combine two smallest values.

**Exit check:** Explain why the heap contains at most one candidate from each source and derive O(N log k).

## Phase 4 — Streaming and online data structures

14. [Kth Largest Element in a Stream](./04-streaming-and-online/kth-largest-in-stream.md) — bounded heap as values arrive.
15. [Find Median from Data Stream](./04-streaming-and-online/find-median-from-data-stream.md) — two heaps and balancing.

**Exit check:** Draw the two-heap median structure and state both ordering and size invariants.

## Phase 5 — Greedy scheduling and reachability

16. [Minimum Number of Refueling Stops](./05-greedy-scheduling/minimum-refueling-stops.md) — defer choices; take the best previously reachable option.
17. [Hand of Straights](./05-greedy-scheduling/hand-of-straights.md) — frequency-driven construction.
18. [Task Scheduler](./05-greedy-scheduling/task-scheduler.md) — frequency bound and cooldown frames.

**Exit check:** Identify the greedy choice, prove why it is safe, and test empty/minimal inputs.

## Recommended session loop

1. **Preview (2–3 min):** Read only the problem and constraints.
2. **Attempt:** Solve without viewing the code. Record where you got stuck.
3. **Reconstruct:** Explain the invariant and derive complexity.
4. **Compare:** Review the saved implementation and `CODE-REVIEW.md`.
5. **Test:** Run normal, boundary, duplicate and empty cases where applicable.
6. **Recall:** Answer the note's active-recall question with the code closed.
7. **Schedule:** Record the next review date in `PROGRESS.md`.

## Mastery definition

A problem is *mastered* only when you can:
- state the pattern and invariant;
- implement the core operations without copying;
- explain time and auxiliary-space complexity;
- name at least two edge cases;
- solve a small variation or explain what would change.
