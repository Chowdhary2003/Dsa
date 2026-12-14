# Stack & Queue — Problem Atlas

> **36 problems · 6 topics · C++17**

**Start here:** [Problem progress](PROGRESS.md) · [All problem folders](problems/)

## Topic overview

| # | Topic | Problems | Open folder |
|---:|---|---:|---|
| 01 | Data structure implementations | 10 | [Browse](problems/01-data-structure-implementations/) |
| 02 | Stack fundamentals | 6 | [Browse](problems/02-stack-fundamentals/) |
| 03 | Queue and BFS patterns | 4 | [Browse](problems/03-queue-and-bfs-patterns/) |
| 04 | Monotonic stack | 10 | [Browse](problems/04-monotonic-stack/) |
| 05 | Greedy stack applications | 3 | [Browse](problems/05-greedy-stack-applications/) |
| 06 | Data structure design | 3 | [Browse](problems/06-data-structure-design/) |

## All problems

Expand only the topic you are working on. Each entry opens the problem note directly.

<details>
<summary><strong>01 — Data structure implementations</strong> · 10 problems</summary>

| Problem | Main pattern |
|---|---|
| [Implement Queue Using Array](problems/01-data-structure-implementations/implement-queue-using-array.md) | Circular buffer |
| [Implement Queue Using Linked List](problems/01-data-structure-implementations/implement-queue-using-linked-list.md) | Linked-list queue |
| [Implement Queue Using Two Stacks — Lazy Transfer](problems/01-data-structure-implementations/implement-queue-using-two-stacks-lazy.md) | Queue via two stacks (lazy transfer) |
| [Implement Queue Using Two Stacks — Query API](problems/01-data-structure-implementations/implement-queue-using-two-stacks-query-api.md) | Queue via two stacks (query API) |
| [Implement Stack Using Array](problems/01-data-structure-implementations/implement-stack-using-array.md) | Dynamic array stack |
| [Implement Stack Using Linked List](problems/01-data-structure-implementations/implement-stack-using-linked-list.md) | Linked-list stack |
| [Implement Stack Using One Queue](problems/01-data-structure-implementations/implement-stack-using-single-queue.md) | Stack via one queue |
| [Implement Stack Using Two Queues](problems/01-data-structure-implementations/implement-stack-using-two-queues.md) | Stack via two queues |
| [N Queues Using One Array](problems/01-data-structure-implementations/n-queues-using-one-array.md) | Shared array with free-list links |
| [N Stacks Using One Array](problems/01-data-structure-implementations/n-stacks-in-one-array.md) | Shared array with free-list links |

</details>

<details>
<summary><strong>02 — Stack fundamentals</strong> · 6 problems</summary>

| Problem | Main pattern |
|---|---|
| [Balanced Parentheses](problems/02-stack-fundamentals/balanced-parentheses.md) | Delimiter matching |
| [Basic Calculator](problems/02-stack-fundamentals/basic-calculator.md) | Expression parsing and stack state |
| [Evaluate Reverse Polish Notation](problems/02-stack-fundamentals/evaluate-reverse-polish-notation.md) | Operand stack |
| [Sort a Stack](problems/02-stack-fundamentals/sort-a-stack.md) | Recursive stack insertion |
| [The Celebrity Problem](problems/02-stack-fundamentals/celebrity-problem.md) | Candidate elimination |
| [Valid Parentheses](problems/02-stack-fundamentals/valid-parentheses.md) | Delimiter matching |

</details>

<details>
<summary><strong>03 — Queue and BFS patterns</strong> · 4 problems</summary>

| Problem | Main pattern |
|---|---|
| [Reverse First K Elements of a Queue](problems/03-queue-and-bfs-patterns/reverse-first-k-of-a-queue.md) | Queue plus auxiliary stack |
| [Reverse Queue](problems/03-queue-and-bfs-patterns/reverse-queue.md) | Queue plus auxiliary stack |
| [Rotting Oranges](problems/03-queue-and-bfs-patterns/rotting-oranges.md) | Multi-source BFS |
| [Sliding Window Maximum](problems/03-queue-and-bfs-patterns/sliding-window-maximum.md) | Monotonic deque |

</details>

<details>
<summary><strong>04 — Monotonic stack</strong> · 10 problems</summary>

| Problem | Main pattern |
|---|---|
| [Largest Rectangle in Histogram](problems/04-monotonic-stack/largest-rectangle-in-histogram.md) | Monotonic increasing stack |
| [Maximal Rectangle](problems/04-monotonic-stack/maximal-rectangle.md) | Histogram reduction plus monotonic stack |
| [Maximum of Minimums for Every Window Size](problems/04-monotonic-stack/maximum-of-minimums-for-every-window-size.md) | Previous/next smaller boundaries |
| [Next Greater Element (Array)](problems/04-monotonic-stack/next-greater-element.md) | Next-greater monotonic stack |
| [Next Greater Element I](problems/04-monotonic-stack/next-greater-element-i.md) | Monotonic stack plus value lookup |
| [Next Greater Element II](problems/04-monotonic-stack/next-greater-element-ii.md) | Circular monotonic stack |
| [Next Smaller Element](problems/04-monotonic-stack/next-smaller-element.md) | Next-smaller monotonic stack |
| [Online Stock Span](problems/04-monotonic-stack/online-stock-span.md) | Previous greater element / compressed spans |
| [Sum of Subarray Minimums](problems/04-monotonic-stack/sum-of-subarray-minimums.md) | Monotonic stack contribution counting |
| [Sum of Subarray Ranges](problems/04-monotonic-stack/sum-of-subarray-ranges.md) | Maximum and minimum contribution counting |

</details>

<details>
<summary><strong>05 — Greedy stack applications</strong> · 3 problems</summary>

| Problem | Main pattern |
|---|---|
| [Asteroid Collision](problems/05-greedy-stack-applications/asteroid-collision.md) | Collision simulation with a stack |
| [Remove K Digits](problems/05-greedy-stack-applications/remove-k-digits.md) | Greedy monotonic stack |
| [Trapping Rain Water](problems/05-greedy-stack-applications/trapping-rain-water.md) | Two pointers with running maxima |

</details>

<details>
<summary><strong>06 — Data structure design</strong> · 3 problems</summary>

| Problem | Main pattern |
|---|---|
| [LFU Cache](problems/06-data-structure-design/lfu-cache.md) | Frequency buckets plus recency lists |
| [LRU Cache](problems/06-data-structure-design/lru-cache.md) | Hash map plus doubly linked list |
| [Min Stack](problems/06-data-structure-design/min-stack.md) | Auxiliary minimum stack |

</details>

## Find a problem instantly

On the repository **Code** page, press **`t`** to open GitHub’s **Go to file** finder. Type a problem title or part of its filename; this is the quickest way to jump directly to a note without scrolling through folders.

## Add more problems without extra tooling

1. Add the new Markdown note inside its existing numbered topic folder.
2. Keep the front matter fields `title`, `category`, `pattern`, `language`, and `record_type` consistent with the other notes.
3. Add one row to that topic in this atlas and one row to the matching section in [PROGRESS.md](PROGRESS.md).

> **Scaling note:** GitHub’s folder view and **Go to file** finder reflect newly committed files automatically. This README and the progress tracker are ordinary Markdown, so their curated tables do not update themselves. Keeping the folders as the source of truth plus this compact topic index is the no-setup option; automatic table generation would require automation or another tool.
