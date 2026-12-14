# Priority Queues & Heaps — Problem Dashboard

**18 problems · 5 topics · C++**

[Open the progress tracker](./PROGRESS.md) · Browse the topic folders below.

## Topic overview

| Topic | Problems | Folder |
|---|---:|---|
| Heap fundamentals | 4 | [`01-heap-fundamentals/`](./01-heap-fundamentals/) |
| Top K & selection | 6 | [`02-top-k-and-selection/`](./02-top-k-and-selection/) |
| K-way merge & aggregation | 3 | [`03-k-way-merge-and-aggregation/`](./03-k-way-merge-and-aggregation/) |
| Streaming & online | 2 | [`04-streaming-and-online/`](./04-streaming-and-online/) |
| Greedy scheduling | 3 | [`05-greedy-scheduling/`](./05-greedy-scheduling/) |

**Difficulty:** 3 Easy · 11 Medium · 4 Hard

**Supporting code:** [`reference/`](./reference/) contains 2 C++ reference examples.

## Complete problem index

| # | Problem | Topic | Main pattern | Level |
|---:|---|---|---|---|
| 1 | [Implement Max Heap](./01-heap-fundamentals/implement-max-heap.md) | Heap fundamentals | Binary max-heap | Medium |
| 2 | [Implement a priority queue](./01-heap-fundamentals/implement-priority-queue.md) | Heap fundamentals | Binary max-heap | Medium |
| 3 | [Min heap](./01-heap-fundamentals/min-heap-implementation.md) | Heap fundamentals | Binary min-heap | Easy |
| 4 | [Convert Min-Heap to Max-Heap](./01-heap-fundamentals/min-heap-to-max-heap.md) | Heap fundamentals | Bottom-up heapify | Easy |
| 5 | [K Closest Points to Origin](./02-top-k-and-selection/k-closest-points.md) | Top K & selection | Bounded max-heap | Medium |
| 6 | [Kth Largest Element in an Array](./02-top-k-and-selection/kth-largest-element-in-array.md) | Top K & selection | Bounded min-heap | Medium |
| 7 | [Kth largest subarray sum](./02-top-k-and-selection/kth-largest-subarray-sum.md) | Top K & selection | Enumerate + bounded min-heap | Hard |
| 8 | [Kth smallest & largest element](./02-top-k-and-selection/kth-smallest-largest-quickselect.md) | Top K & selection | Quickselect / partition | Medium |
| 9 | [Maximum Sum Combination](./02-top-k-and-selection/maximum-sum-combinations.md) | Top K & selection | Best-first search + max-heap | Hard |
| 10 | [Top K Frequent Elements](./02-top-k-and-selection/top-k-frequent-elements.md) | Top K & selection | Frequency map + bounded min-heap | Medium |
| 11 | [Connect N Ropes With Minimum Cost](./03-k-way-merge-and-aggregation/connect-n-ropes-minimum-cost.md) | K-way merge | Repeated two-minimum extraction | Easy |
| 12 | [Merge K Sorted Arrays](./03-k-way-merge-and-aggregation/merge-k-sorted-arrays.md) | K-way merge | K-way merge + min-heap | Medium |
| 13 | [Merge k Sorted Lists](./03-k-way-merge-and-aggregation/merge-k-sorted-lists.md) | K-way merge | K-way merge + min-heap | Hard |
| 14 | [Find Median from Data Stream](./04-streaming-and-online/find-median-from-data-stream.md) | Streaming & online | Two heaps | Hard |
| 15 | [Kth Largest Element in a Stream](./04-streaming-and-online/kth-largest-in-stream.md) | Streaming & online | Fixed-size min-heap | Medium |
| 16 | [Hand of Straights](./05-greedy-scheduling/hand-of-straights.md) | Greedy scheduling | Greedy frequency map | Medium |
| 17 | [Minimum Number of Refueling Stops](./05-greedy-scheduling/minimum-refueling-stops.md) | Greedy scheduling | Greedy + max-heap | Medium |
| 18 | [Task Scheduler](./05-greedy-scheduling/task-scheduler.md) | Greedy scheduling | Frequency counting / greedy bound | Medium |

## How to use this page

- **Scan:** use the single index above to compare every problem, topic, pattern and difficulty.
- **Jump:** select a problem title to open its full statement, code, test cases and learning checkpoint.
- **Find:** use your browser's Find command (`Ctrl+F` / `Cmd+F`) for a title or pattern.
- **Track:** use [`PROGRESS.md`](./PROGRESS.md) for attempts, independent solves and revision history.

## Adding a problem

1. Add the problem file to the appropriate topic folder.
2. Add one row for it to the problem index above.
3. Add its progress row to [`PROGRESS.md`](./PROGRESS.md).

Keep each problem's frontmatter `topic`, `pattern` and `difficulty` aligned with the dashboard row. This is a plain GitHub Markdown index: no workflow, script, Pages site, extension or external service is required. The index is updated manually when you add a problem.
