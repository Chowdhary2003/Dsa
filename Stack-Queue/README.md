# Stack & Queue — Learning Repository

A focused C++17 repository for **storing, understanding, practising, and revising** Stack and Queue problems. Each problem has one Markdown note containing the prompt, available solution material, complexity, examples, and active-recall checkpoints.

**36 problems · 6 topic groups · C++17 baseline**

## Repository map

```text
.
├── README.md
├── LEARNING_PATH.md
├── PATTERN_CHEATSHEET.md
├── REVISION_WORKFLOW.md
├── PROGRESS.md
├── CONTRIBUTING.md
├── problems/
│   ├── 01-data-structure-implementations/
│   ├── 02-stack-fundamentals/
│   ├── 03-queue-and-bfs-patterns/
│   ├── 04-monotonic-stack/
│   ├── 05-greedy-stack-applications/
│   └── 06-data-structure-design/
├── templates/
│   ├── PROBLEM_TEMPLATE.md
│   └── REVISION_LOG_TEMPLATE.md
└── scripts/
    ├── validate_repo.py
    └── compile_cpp_blocks.py
```

## Browse by topic

### Foundations: implement stacks, queues, and shared storage

- [Implement Queue Using Array](problems/01-data-structure-implementations/implement-queue-using-array.md) — Circular buffer
- [Implement Queue Using Linked List](problems/01-data-structure-implementations/implement-queue-using-linked-list.md) — Linked-list queue
- [Implement Queue Using Two Stacks — Lazy Transfer](problems/01-data-structure-implementations/implement-queue-using-two-stacks-lazy.md) — Queue via two stacks (lazy transfer)
- [Implement Queue Using Two Stacks — Query API](problems/01-data-structure-implementations/implement-queue-using-two-stacks-query-api.md) — Queue via two stacks (query API)
- [Implement Stack Using Array](problems/01-data-structure-implementations/implement-stack-using-array.md) — Dynamic array stack
- [Implement Stack Using Linked List](problems/01-data-structure-implementations/implement-stack-using-linked-list.md) — Linked-list stack
- [Implement Stack Using One Queue](problems/01-data-structure-implementations/implement-stack-using-single-queue.md) — Stack via one queue
- [Implement Stack Using Two Queues](problems/01-data-structure-implementations/implement-stack-using-two-queues.md) — Stack via two queues
- [N Queues Using One Array](problems/01-data-structure-implementations/n-queues-using-one-array.md) — Shared array with free-list links
- [N Stacks Using One Array](problems/01-data-structure-implementations/n-stacks-in-one-array.md) — Shared array with free-list links

### Stack fundamentals and expression problems

- [Balanced Parentheses](problems/02-stack-fundamentals/balanced-parentheses.md) — Delimiter matching
- [Basic Calculator](problems/02-stack-fundamentals/basic-calculator.md) — Expression parsing and stack state
- [Evaluate Reverse Polish Notation](problems/02-stack-fundamentals/evaluate-reverse-polish-notation.md) — Operand stack
- [Sort a Stack](problems/02-stack-fundamentals/sort-a-stack.md) — Recursive stack insertion
- [The Celebrity Problem](problems/02-stack-fundamentals/celebrity-problem.md) — Candidate elimination
- [Valid Parentheses](problems/02-stack-fundamentals/valid-parentheses.md) — Delimiter matching

### Queue, deque, and breadth-first search patterns

- [Reverse First K Elements of a Queue](problems/03-queue-and-bfs-patterns/reverse-first-k-of-a-queue.md) — Queue plus auxiliary stack
- [Reverse Queue](problems/03-queue-and-bfs-patterns/reverse-queue.md) — Queue plus auxiliary stack
- [Rotting Oranges](problems/03-queue-and-bfs-patterns/rotting-oranges.md) — Multi-source BFS
- [Sliding Window Maximum](problems/03-queue-and-bfs-patterns/sliding-window-maximum.md) — Monotonic deque

### Monotonic stacks and contribution counting

- [Largest Rectangle in Histogram](problems/04-monotonic-stack/largest-rectangle-in-histogram.md) — Monotonic increasing stack
- [Maximal Rectangle](problems/04-monotonic-stack/maximal-rectangle.md) — Histogram reduction plus monotonic stack
- [Maximum of Minimums for Every Window Size](problems/04-monotonic-stack/maximum-of-minimums-for-every-window-size.md) — Previous/next smaller boundaries
- [Next Greater Element (Array)](problems/04-monotonic-stack/next-greater-element.md) — Next-greater monotonic stack
- [Next Greater Element I](problems/04-monotonic-stack/next-greater-element-i.md) — Monotonic stack plus value lookup
- [Next Greater Element II](problems/04-monotonic-stack/next-greater-element-ii.md) — Circular monotonic stack
- [Next Smaller Element](problems/04-monotonic-stack/next-smaller-element.md) — Next-smaller monotonic stack
- [Online Stock Span](problems/04-monotonic-stack/online-stock-span.md) — Previous greater element / compressed spans
- [Sum of Subarray Minimums](problems/04-monotonic-stack/sum-of-subarray-minimums.md) — Monotonic stack contribution counting
- [Sum of Subarray Ranges](problems/04-monotonic-stack/sum-of-subarray-ranges.md) — Maximum and minimum contribution counting

### Greedy and two-pointer applications

- [Asteroid Collision](problems/05-greedy-stack-applications/asteroid-collision.md) — Collision simulation with a stack
- [Remove K Digits](problems/05-greedy-stack-applications/remove-k-digits.md) — Greedy monotonic stack
- [Trapping Rain Water](problems/05-greedy-stack-applications/trapping-rain-water.md) — Two pointers with running maxima

### Design problems and caches

- [LFU Cache](problems/06-data-structure-design/lfu-cache.md) — Frequency buckets plus recency lists
- [LRU Cache](problems/06-data-structure-design/lru-cache.md) — Hash map plus doubly linked list
- [Min Stack](problems/06-data-structure-design/min-stack.md) — Auxiliary minimum stack

## Recommended workflow

1. Follow the staged order in [LEARNING_PATH.md](LEARNING_PATH.md); do not start by memorising code.
2. Before opening a solution, write the invariant and a short brute-force idea.
3. Implement from memory, then compare edge cases and complexity with the note.
4. Use [PATTERN_CHEATSHEET.md](PATTERN_CHEATSHEET.md) to connect related problems.
5. Schedule recall sessions with [REVISION_WORKFLOW.md](REVISION_WORKFLOW.md) and mark progress in [PROGRESS.md](PROGRESS.md).

## Repository conventions

- **Language baseline:** C++17. Snippets are written for common online-judge signatures unless the note explicitly mentions a platform-provided type or API.
- **Source of truth:** the problem note. Keeping the statement, explanation, implementation, and examples together avoids duplicated code drifting out of sync.
- **Complexity:** distinguish worst-case from amortized complexity; do not label a one-time transfer as O(1) without explaining amortisation.
- **Validation:** run `python3 scripts/validate_repo.py` after editing or adding notes. Run `python3 scripts/compile_cpp_blocks.py` to syntax-check every C++ code block with a local `g++` compiler.

> The repository contains curated notes, not a claim that every snippet has been compiled against every judge's exact wrapper. Platform-specific signatures and constraints should be checked before submission.
