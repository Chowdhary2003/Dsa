# Pattern Cheatsheet — Priority Queues & Heaps

## Binary heap mechanics

For a zero-based array representation:

| Node | Index |
|---|---:|
| Parent of `i` (`i > 0`) | `(i - 1) / 2` |
| Left child | `2*i + 1` |
| Right child | `2*i + 2` |

| Operation | Min-heap / max-heap cost |
|---|---:|
| Read root | O(1) |
| Insert + sift-up | O(log n) |
| Remove root + sift-down | O(log n) |
| Build heap bottom-up | O(n) |
| Search for arbitrary value | O(n) |
| Change key at known index | O(log n) |

The heap is **partially ordered**, not fully sorted. Only the parent/child property is guaranteed.

## Choose the heap direction from what must be removed

| Goal | Structure | Why |
|---|---|---|
| Keep the k largest values | Min-heap of size k | Root is the smallest retained value; evict it when a better value arrives |
| Keep the k smallest values | Max-heap of size k | Root is the largest retained value; evict it when a smaller value arrives |
| Repeatedly consume the smallest candidate | Min-heap | Best next candidate is at the root |
| Repeatedly consume the largest candidate | Max-heap | Best next candidate is at the root |
| Running median | Max-heap lower half + min-heap upper half | Roots are the two middle values |

## Core patterns

### 1. Bounded top-k heap

1. Push each candidate.
2. If heap size exceeds k, pop the root.
3. After processing all candidates, the heap contains the k best seen so far.

Typical time: O(n log k). Auxiliary heap space: O(k).

Used by:
- [Kth Largest Element in an Array](./02-top-k-and-selection/kth-largest-element-in-array.md)
- [Top K Frequent Elements](./02-top-k-and-selection/top-k-frequent-elements.md)
- [K Closest Points to Origin](./02-top-k-and-selection/k-closest-points.md)

### 2. K-way merge

1. Insert the first available element from each non-empty sorted source.
2. Pop the smallest.
3. Insert the next element from that same source.
4. Continue until the heap is empty.

For N total elements and k sources: O(N log k) time, O(k) heap space.

Used by:
- [Merge K Sorted Arrays](./03-k-way-merge-and-aggregation/merge-k-sorted-arrays.md)
- [Merge k Sorted Lists](./03-k-way-merge-and-aggregation/merge-k-sorted-lists.md)

### 3. Two heaps for median

- `lower`: max-heap.
- `upper`: min-heap.
- Every lower value <= every upper value.
- `lower.size()` is equal to `upper.size()` or one larger.

Odd count: root of `lower`. Even count: average of both roots. Convert to a wider/floating type **before** adding to avoid overflow.

### 4. Greedy with a heap

Use a heap when the next action depends on the best previously available candidate:
- largest reachable fuel station;
- two shortest ropes;
- highest-priority currently eligible item.

The heap organizes candidates; the greedy proof explains why selecting the root is safe.

### 5. Quickselect is not a heap

Quickselect partitions around a pivot and narrows the active interval. It has expected O(n) time with randomized pivots and worst-case O(n²); it does not maintain a heap.

See [corrected reference implementation](./reference/quickselect.cpp).

## Complexity symbols

- `n`: number of input elements.
- `k`: requested rank / retained heap capacity / number of streams (state which meaning applies).
- `U`: number of unique values after frequency counting.
- `N`: total number of elements across all input streams.

Avoid writing a bare `O(n log k)` without defining n and k.
