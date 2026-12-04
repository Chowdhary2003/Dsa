# Priority Queues & Heaps — DSA Learning Repository

A structured C++ study library for heap fundamentals, top-k selection, k-way merging, online data structures, and greedy scheduling.

> **Scope:** All 18 source problem notes are retained. Their original problem statements, code snippets, examples, and existing wording remain in each reorganized note. The YAML metadata and learning checkpoints are additions; review findings are kept separate and explicitly labeled.

## Start here

1. Read [STUDY-ROADMAP.md](./STUDY-ROADMAP.md) in order.
2. Use [PATTERN-CHEATSHEET.md](./PATTERN-CHEATSHEET.md) when choosing a data structure.
3. Check [MANIFEST.md](./MANIFEST.md) for the complete source-to-folder mapping.
4. Solve a problem before opening its code.
5. Mark each attempt in [PROGRESS.md](./PROGRESS.md).
6. Revise using [REVISION-CARDS.md](./REVISION-CARDS.md) and [REVISION-SYSTEM.md](./REVISION-SYSTEM.md).
7. Review known defects and caveats in [CODE-REVIEW.md](./CODE-REVIEW.md).

## Repository map

| Folder | What belongs here | Notes |
|---|---|---:|
| `01-heap-fundamentals/` | Heap operations, invariants and conversion | 4 |
| `02-top-k-and-selection/` | Kth selection, top-k, closest points and combinations | 6 |
| `03-k-way-merge-and-aggregation/` | Multiway merge and repeated minimum aggregation | 3 |
| `04-streaming-and-online/` | Online kth value and running median | 2 |
| `05-greedy-scheduling/` | Greedy reachability, frequency scheduling and grouping | 3 |
| `reference/` | Corrected, compile-ready reference examples | 2 |
| `scripts/` | Local repository checks and smoke tests | 2 |

## Full problem index

### 01 Heap Fundamentals (4)

- [Implement Max Heap](./01-heap-fundamentals/implement-max-heap.md)
- [Implement a priority queue](./01-heap-fundamentals/implement-priority-queue.md)
- [Min heap](./01-heap-fundamentals/min-heap-implementation.md)
- [Convert Min-Heap to Max-Heap](./01-heap-fundamentals/min-heap-to-max-heap.md)

### 02 Top K And Selection (6)

- [K Closest Points to Origin](./02-top-k-and-selection/k-closest-points.md)
- [Kth Largest Element in an Array](./02-top-k-and-selection/kth-largest-element-in-array.md)
- [kth largest subarray sum](./02-top-k-and-selection/kth-largest-subarray-sum.md)
- [Kth smallest & largest element](./02-top-k-and-selection/kth-smallest-largest-quickselect.md)
- [Maximum Sum Combination](./02-top-k-and-selection/maximum-sum-combinations.md)
- [Top K Frequent Elements](./02-top-k-and-selection/top-k-frequent-elements.md)

### 03 K Way Merge And Aggregation (3)

- [Connect N Ropes With Minimum Cost](./03-k-way-merge-and-aggregation/connect-n-ropes-minimum-cost.md)
- [Merge K Sorted Arrays](./03-k-way-merge-and-aggregation/merge-k-sorted-arrays.md)
- [Merge k Sorted Lists](./03-k-way-merge-and-aggregation/merge-k-sorted-lists.md)

### 04 Streaming And Online (2)

- [Find Median from Data Stream](./04-streaming-and-online/find-median-from-data-stream.md)
- [Kth Largest Element in a Stream](./04-streaming-and-online/kth-largest-in-stream.md)

### 05 Greedy Scheduling (3)

- [Hand of Straights](./05-greedy-scheduling/hand-of-straights.md)
- [Minimum Number of Refueling Stops](./05-greedy-scheduling/minimum-refueling-stops.md)
- [Task Scheduler](./05-greedy-scheduling/task-scheduler.md)

## Conventions

Each problem note begins with YAML metadata (`id`, `topic`, `pattern`, `difficulty`, `language`, and review status) and ends with a learning checkpoint. The source note itself is preserved in between.

- C++ snippets are not automatically assumed to be standalone translation units; some are judge-format fragments.
- A note marked **inferred** has no complete source problem statement. Do not treat the inferred statement as original source material.
- Complexity is stated in terms of the input sizes relevant to the problem. `N` typically means total input elements; `k` means the retained heap size or number of streams as stated.
- Use `scripts/validate_repository.py` to check metadata and internal links.
- Use `scripts/smoke_test_reference.sh` to compile and run the corrected reference examples (requires a C++17 compiler).

## Next improvement target

After each solve, add one original test case that targets a boundary condition and write down the heap invariant in one sentence. This improves retrieval and debugging more than collecting more snippets.
