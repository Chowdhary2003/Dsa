# Advanced Patterns

Solve arithmetic, random-pointer copying, custom grouping and cache design.

**7 notes** in this section.

| Problem | Difficulty | Pattern | Complexity |
|---|---|---|---|
| [Add 1 to a Number Represented as a Linked List](add-one-to-number-list.md) | Intermediate | reverse, propagate carry, reverse back | O(n) |
| [Add Two Numbers](add-two-numbers.md) | Intermediate | digit-wise addition with carry | O(max(n, m)) |
| [Append Nodes (Skip M, Sum N)](skip-and-sum-groups.md) | Intermediate | alternating skip and aggregate groups | O(L) |
| [Clone a List with Next and Random Pointers](clone-random-pointer-list-variant.md) | Advanced | hash map from original to clone | O(n) |
| [Copy List with Random Pointer](copy-list-with-random-pointer.md) | Advanced | hash map from original to clone | O(n) |
| [Delete a Node Without Access to the Head](delete-given-node-without-head.md) | Intermediate | copy successor value and bypass successor | O(1) |
| [LRU Cache](lru-cache.md) | Advanced | hash map plus doubly linked list | O(1) average get and put |

Return to the [repository home](../README.md).
