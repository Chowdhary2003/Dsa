# Pattern Cheatsheet

Use this as a recall aid after attempting a problem. The problem notes remain the source of truth for each implementation.

## Stack and queue fundamentals

| Pattern | Invariant / operation | Problems |
|---|---|---|
| Delimiter matching | Stack contains unmatched opening delimiters in encounter order; a closer must match the top. | [Valid Parentheses](problems/02-stack-fundamentals/valid-parentheses.md), [Balanced parentheses](problems/02-stack-fundamentals/balanced-parentheses.md) |
| Queue using two stacks | Input stack receives enqueues; transfer to output only when output is empty. Each item moves at most once in each direction. | [Queue using stacks](problems/01-data-structure-implementations/implement-queue-using-two-stacks-lazy.md), [Query API variant](problems/01-data-structure-implementations/implement-queue-using-two-stacks-query-api.md) |
| Stack using queues | Reorder on push so the newest item is at the front; one-queue variant rotates after each insertion. | [Two queues](problems/01-data-structure-implementations/implement-stack-using-two-queues.md), [One queue](problems/01-data-structure-implementations/implement-stack-using-single-queue.md) |
| Shared array / free list | Separate the data array from per-structure head pointers; a free list tracks unused slots. | [N stacks](problems/01-data-structure-implementations/n-stacks-in-one-array.md), [N queues](problems/01-data-structure-implementations/n-queues-using-one-array.md) |

## Monotonic stacks

A monotonic stack stores indices (usually) in a maintained order. The current element resolves some previous indices when the pop condition becomes true.

| Goal | Typical left-to-right pop condition | Result for popped index |
|---|---|---|
| Next greater element | `current > value[top]` | Current value is the next greater element. |
| Next smaller element | `current < value[top]` | Current value is the next smaller element. |
| Stock span | Pop while previous price `<= current price`. | Accumulate compressed spans or use the previous greater boundary. |
| Largest histogram rectangle | Pop while `current height < height[top]` (with a sentinel/end flush). | Current index is the right smaller boundary; new top gives the left boundary. |

### Contribution counting and duplicates

For an index `i`, the number of subarrays in which it is assigned as an extremum is:

\[
(i - L) 	imes (R - i)
\]

where `L` and `R` are the chosen previous/next boundary indices. **Be deliberate about strict versus non-strict comparisons.** For duplicate values, one side must consistently break ties so that a subarray is counted once, not multiple times.

- [Sum of Subarray Minimums](problems/04-monotonic-stack/sum-of-subarray-minimums.md)
- [Sum of Subarray Ranges](problems/04-monotonic-stack/sum-of-subarray-ranges.md)
- [Maximum of Minimums for Every Window Size](problems/04-monotonic-stack/maximum-of-minimums-for-every-window-size.md)

### Circular arrays

For next-greater-in-circular-array problems, simulate a second pass (often by iterating `2n` positions and mapping back with modulo). Do not accidentally write an answer twice or allow the current element to match itself.

- [Next Greater Element II](problems/04-monotonic-stack/next-greater-element-ii.md)

## Monotonic deque

For a maximum sliding window, keep candidate indices in decreasing value order:

1. Expire indices outside the current window from the front.
2. Remove values dominated by the incoming value from the back.
3. Append the new index; the front is the current maximum.

- [Sliding Window Maximum](problems/03-queue-and-bfs-patterns/sliding-window-maximum.md)

## BFS with a queue

For multi-source BFS, enqueue all starting sources before processing. Process a fixed queue-size layer at a time when the answer is measured in steps/minutes. Mark cells when enqueued to avoid duplicate visits.

- [Rotting Oranges](problems/03-queue-and-bfs-patterns/rotting-oranges.md)

## Composite design patterns

- **Min Stack:** store enough minimum-state information to answer `getMin()` in O(1).
- **LRU Cache:** hash map for lookup + doubly linked list for recency order.
- **LFU Cache:** key map + frequency buckets + recency order within each frequency + minimum-frequency tracker.

See [Min Stack](problems/06-data-structure-design/min-stack.md), [LRU Cache](problems/06-data-structure-design/lru-cache.md), and [LFU Cache](problems/06-data-structure-design/lfu-cache.md).
