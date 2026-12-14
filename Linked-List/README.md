# Linked List — Problem Dashboard

> A clear map of the collection. Pick a topic, open a problem, and keep moving forward.

**42 problems** · **6 topic areas** · [Progress tracker](PROGRESS.md)

## Topic overview

| Topic | Problems | Focus | Open index |
|---|---:|---|---|
| **Foundations** | 6 | Build, traverse, search and perform basic list operations. | [View topic](./01-foundations/README.md) |
| **Pointer Techniques** | 10 | Use fast/slow pointers, pointer gaps and cycle invariants. | [View topic](./02-pointer-techniques/README.md) |
| **Reversal and Reordering** | 7 | Reverse, rotate, partition and rearrange nodes in place. | [View topic](./03-reversal-and-reordering/README.md) |
| **Sorting and Merging** | 4 | Merge sorted chains and sort linked lists efficiently. | [View topic](./04-sorting-and-merging/README.md) |
| **Doubly and Multilevel Lists** | 8 | Maintain `prev` links and work with child/multilevel structures. | [View topic](./05-doubly-and-multilevel/README.md) |
| **Advanced Patterns** | 7 | Solve arithmetic, random-pointer copying, custom grouping and cache design. | [View topic](./06-advanced-patterns/README.md) |

## All problems

Expand a topic to scan its problems, difficulty, main pattern, and time complexity. Each problem title opens its full note.

<details>

<summary><strong>Foundations</strong> — 6 problems</summary>

| Problem | Difficulty | Main pattern | Time |
|---|---|---|---|
| [Construct a Linked List from an Array](./01-foundations/construct-singly-list.md) | Beginner | tail construction | O(n) |
| [Delete the Xth Node](./01-foundations/delete-xth-node.md) | Beginner | position-based traversal | O(n) |
| [Deletion of a Node](./01-foundations/delete-head-or-tail.md) | Beginner | head/tail removal | O(n) worst case |
| [Inserting a Node](./01-foundations/linked-list-insertion-operations.md) | Beginner | head/tail/after-node insertion | O(1) at head or after a known node; O(n) at tail without a tail pointer |
| [Length of a Linked List](./01-foundations/length-of-linked-list.md) | Beginner | linear traversal | O(n) |
| [Search an Element](./01-foundations/search-linked-list.md) | Beginner | linear search | O(n) |

[Open the Foundations topic page](./01-foundations/README.md)

</details>

<details>

<summary><strong>Pointer Techniques</strong> — 10 problems</summary>

| Problem | Difficulty | Main pattern | Time |
|---|---|---|---|
| [Delete the Middle Node](./02-pointer-techniques/delete-middle-node.md) | Intermediate | slow/fast plus predecessor | O(n) |
| [Detect a Loop in a Linked List](./02-pointer-techniques/detect-loop-floyd-variant.md) | Intermediate | Floyd cycle detection | O(n) |
| [Detect and Remove a Loop](./02-pointer-techniques/detect-and-remove-loop.md) | Advanced | Floyd detection plus cycle break | O(n) |
| [Intersection of Two Linked Lists](./02-pointer-techniques/intersection-of-two-lists.md) | Intermediate | pointer switching | O(n + m) |
| [Length of a Loop](./02-pointer-techniques/length-of-loop.md) | Intermediate | cycle meeting point and one full lap | O(n) |
| [Linked List Cycle](./02-pointer-techniques/linked-list-cycle.md) | Intermediate | Floyd cycle detection | O(n) |
| [Linked List Cycle II](./02-pointer-techniques/linked-list-cycle-ii.md) | Advanced | Floyd cycle entry phase | O(n) |
| [Middle of the Linked List](./02-pointer-techniques/middle-of-linked-list.md) | Beginner | slow and fast pointers | O(n) |
| [Node Where the Cycle Begins](./02-pointer-techniques/cycle-entry-node-variant.md) | Advanced | Floyd cycle entry phase | O(n) |
| [Remove Nth Node From End](./02-pointer-techniques/remove-nth-from-end.md) | Intermediate | fixed pointer gap and dummy node | O(n) |

[Open the Pointer Techniques topic page](./02-pointer-techniques/README.md)

</details>

<details>

<summary><strong>Reversal and Reordering</strong> — 7 problems</summary>

| Problem | Difficulty | Main pattern | Time |
|---|---|---|---|
| [Group Nodes by Position Parity](./03-reversal-and-reordering/group-by-position-parity.md) | Intermediate | stable odd/even index chains | O(n) |
| [Palindrome Linked List](./03-reversal-and-reordering/palindrome-linked-list.md) | Intermediate | find middle, reverse half, compare | O(n) |
| [Partition Nodes by Value Parity](./03-reversal-and-reordering/partition-by-value-parity.md) | Intermediate | stable even/odd value chains | O(n) |
| [Reverse a Linked List](./03-reversal-and-reordering/reverse-singly-linked-list.md) | Beginner | iterative pointer reversal; recursive variant | O(n) |
| [Reverse Nodes in K-Group](./03-reversal-and-reordering/reverse-k-group.md) | Advanced | bounded group reversal | O(n) |
| [Rotate a Linked List](./03-reversal-and-reordering/rotate-list.md) | Intermediate | tail-to-head ring and cut | O(n) |
| [Swap Nodes in Pairs](./03-reversal-and-reordering/swap-nodes-in-pairs.md) | Intermediate | dummy node and local pointer rewiring | O(n) |

[Open the Reversal and Reordering topic page](./03-reversal-and-reordering/README.md)

</details>

<details>

<summary><strong>Sorting and Merging</strong> — 4 problems</summary>

| Problem | Difficulty | Main pattern | Time |
|---|---|---|---|
| [Insertion Sort in a Linked List](./04-sorting-and-merging/insertion-sort-linked-list.md) | Intermediate | sorted prefix and insertion scan | O(n^2) |
| [Merge Two Sorted Lists](./04-sorting-and-merging/merge-two-sorted-lists.md) | Beginner | two-pointer merge with dummy head | O(n + m) |
| [Sort a Linked List of 0s, 1s and 2s](./04-sorting-and-merging/sort-linked-list-012.md) | Beginner | frequency count and value rewrite | O(n) |
| [Sort the Linked List](./04-sorting-and-merging/sort-linked-list-merge-sort.md) | Advanced | linked-list merge sort | O(n log n) |

[Open the Sorting and Merging topic page](./04-sorting-and-merging/README.md)

</details>

<details>

<summary><strong>Doubly and Multilevel Lists</strong> — 8 problems</summary>

| Problem | Difficulty | Main pattern | Time |
|---|---|---|---|
| [Construct a Doubly Linked List from an Array](./05-doubly-and-multilevel/construct-doubly-list.md) | Beginner | tail construction with prev links | O(n) |
| [Delete All Occurrences of a Key in a DLL](./05-doubly-and-multilevel/delete-key-all-occurrences-dll.md) | Intermediate | safe traversal while deleting | O(n) |
| [Delete at a Given Position in a DLL](./05-doubly-and-multilevel/delete-position-dll.md) | Intermediate | reconnect prev and next | O(n) |
| [Find Pairs with a Given Sum in a DLL](./05-doubly-and-multilevel/pairs-with-sum-dll.md) | Intermediate | two pointers from both ends | O(n) |
| [Flatten a Multilevel Linked List](./05-doubly-and-multilevel/flatten-multilevel-linked-list.md) | Advanced | pairwise merge or min-heap k-way merge | Pairwise recursive merge: O(Nk) worst case; heap merge: O(N log k) |
| [Insert at a Given Position in a DLL](./05-doubly-and-multilevel/insert-after-position-dll.md) | Intermediate | four-link insertion | O(p) |
| [Remove Duplicates from a Sorted DLL](./05-doubly-and-multilevel/remove-duplicates-sorted-dll.md) | Intermediate | adjacent duplicate removal | O(n) |
| [Reverse a Doubly Linked List](./05-doubly-and-multilevel/reverse-doubly-linked-list.md) | Intermediate | swap next and prev links | O(n) |

[Open the Doubly and Multilevel Lists topic page](./05-doubly-and-multilevel/README.md)

</details>

<details>

<summary><strong>Advanced Patterns</strong> — 7 problems</summary>

| Problem | Difficulty | Main pattern | Time |
|---|---|---|---|
| [Add 1 to a Number Represented as a Linked List](./06-advanced-patterns/add-one-to-number-list.md) | Intermediate | reverse, propagate carry, reverse back | O(n) |
| [Add Two Numbers](./06-advanced-patterns/add-two-numbers.md) | Intermediate | digit-wise addition with carry | O(max(n, m)) |
| [Append Nodes (Skip M, Sum N)](./06-advanced-patterns/skip-and-sum-groups.md) | Intermediate | alternating skip and aggregate groups | O(L) |
| [Clone a List with Next and Random Pointers](./06-advanced-patterns/clone-random-pointer-list-variant.md) | Advanced | hash map from original to clone | O(n) |
| [Copy List with Random Pointer](./06-advanced-patterns/copy-list-with-random-pointer.md) | Advanced | hash map from original to clone | O(n) |
| [Delete a Node Without Access to the Head](./06-advanced-patterns/delete-given-node-without-head.md) | Intermediate | copy successor value and bypass successor | O(1) |
| [LRU Cache](./06-advanced-patterns/lru-cache.md) | Advanced | hash map plus doubly linked list | O(1) average get and put |

[Open the Advanced Patterns topic page](./06-advanced-patterns/README.md)

</details>

## A simple workflow

1. Choose a topic from the overview or expand it above.
2. Open a problem and work through the note.
3. Update its checkpoints in **[PROGRESS.md](PROGRESS.md)** when you can explain and reproduce the solution.

## Adding a problem

To keep this dashboard useful as the collection grows, use the same small update routine in GitHub:

1. Add the new problem note to its topic folder.
2. Add one row to that topic's `README.md`.
3. Add the problem and its checkpoints to `PROGRESS.md`.
4. Add one row to the matching topic table above and update the topic and total counts.

---

**Everything stays inside this repository.** This page uses GitHub-flavored Markdown and native collapsible sections—no site, plugin, action, or external service is required.
