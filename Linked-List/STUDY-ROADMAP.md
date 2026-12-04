# Study Roadmap

Work through the sections in order. The sequence moves from basic pointer manipulation to multi-pointer reasoning, then to more complex structural transformations.

## Phase 1 — Build confidence with nodes

**Goal:** Become fluent in traversal, head/tail handling and basic mutation.

1. [Construct a Linked List from an Array](01-foundations/construct-singly-list.md)
2. [Length of a Linked List](01-foundations/length-of-linked-list.md)
3. [Search an Element](01-foundations/search-linked-list.md)
4. [Inserting a Node](01-foundations/linked-list-insertion-operations.md)
5. [Deletion of a Node](01-foundations/delete-head-or-tail.md)
6. [Delete the Xth Node](01-foundations/delete-xth-node.md)

**Checkpoint:** Implement traversal, insertion and deletion from memory. Explain how the head changes.

## Phase 2 — Master pointer movement

**Goal:** Understand fast/slow pointers, pointer gaps and cycle mathematics.

1. [Middle of the Linked List](02-pointer-techniques/middle-of-linked-list.md)
2. [Delete the Middle Node](02-pointer-techniques/delete-middle-node.md)
3. [Remove Nth Node From End](02-pointer-techniques/remove-nth-from-end.md)
4. [Linked List Cycle](02-pointer-techniques/linked-list-cycle.md)
5. [Detect a Loop in a Linked List](02-pointer-techniques/detect-loop-floyd-variant.md)
6. [Length of a Loop](02-pointer-techniques/length-of-loop.md)
7. [Linked List Cycle II](02-pointer-techniques/linked-list-cycle-ii.md)
8. [Node Where the Cycle Begins](02-pointer-techniques/cycle-entry-node-variant.md)
9. [Detect and Remove a Loop](02-pointer-techniques/detect-and-remove-loop.md)
10. [Intersection of Two Linked Lists](02-pointer-techniques/intersection-of-two-lists.md)

**Checkpoint:** Derive the Floyd cycle-entry method rather than memorising pointer resets.

## Phase 3 — Reversal and in-place restructuring

**Goal:** Make pointer rewiring safe and systematic.

1. [Reverse a Linked List](03-reversal-and-reordering/reverse-singly-linked-list.md)
2. [Swap Nodes in Pairs](03-reversal-and-reordering/swap-nodes-in-pairs.md)
3. [Group Nodes by Position Parity](03-reversal-and-reordering/group-by-position-parity.md)
4. [Partition by Value Parity](03-reversal-and-reordering/partition-by-value-parity.md)
5. [Palindrome Linked List](03-reversal-and-reordering/palindrome-linked-list.md)
6. [Rotate List](03-reversal-and-reordering/rotate-list.md)
7. [Reverse Nodes in K-Group](03-reversal-and-reordering/reverse-k-group.md)

**Checkpoint:** For every transformation, draw the links before and after; identify which node owns each reconnecting pointer.

## Phase 4 — Merge and sort

**Goal:** Recognise merge as a reusable linked-list primitive.

1. [Merge Two Sorted Lists](04-sorting-and-merging/merge-two-sorted-lists.md)
2. [Sort a Linked List of 0s, 1s and 2s](04-sorting-and-merging/sort-linked-list-012.md)
3. [Insertion Sort in a Linked List](04-sorting-and-merging/insertion-sort-linked-list.md)
4. [Sort the Linked List](04-sorting-and-merging/sort-linked-list-merge-sort.md)

**Checkpoint:** Compare insertion sort and merge sort: when does each technique make sense, and what are their complexity trade-offs?

## Phase 5 — Doubly and multilevel lists

**Goal:** Maintain both directions and reason about multi-chain structures.

1. [Construct a Doubly Linked List](05-doubly-and-multilevel/construct-doubly-list.md)
2. [Insert at a Given Position](05-doubly-and-multilevel/insert-after-position-dll.md)
3. [Delete at a Given Position](05-doubly-and-multilevel/delete-position-dll.md)
4. [Delete All Occurrences of a Key](05-doubly-and-multilevel/delete-key-all-occurrences-dll.md)
5. [Remove Duplicates from a Sorted DLL](05-doubly-and-multilevel/remove-duplicates-sorted-dll.md)
6. [Find Pairs with a Given Sum](05-doubly-and-multilevel/pairs-with-sum-dll.md)
7. [Reverse a DLL](05-doubly-and-multilevel/reverse-doubly-linked-list.md)
8. [Flatten a Multilevel Linked List](05-doubly-and-multilevel/flatten-multilevel-linked-list.md)

**Checkpoint:** Verify `next` and `prev` after every mutation. For flattening, distinguish pairwise merge from heap-based k-way merge.

## Phase 6 — Advanced patterns and design

**Goal:** Combine linked-list operations with arithmetic, hashing and data-structure design.

1. [Add Two Numbers](06-advanced-patterns/add-two-numbers.md)
2. [Add 1 to a Number Represented as a Linked List](06-advanced-patterns/add-one-to-number-list.md)
3. [Append Nodes (Skip M, Sum N)](06-advanced-patterns/skip-and-sum-groups.md)
4. [Copy List with Random Pointer](06-advanced-patterns/copy-list-with-random-pointer.md)
5. [Clone a List with Next and Random Pointers](06-advanced-patterns/clone-random-pointer-list-variant.md)
6. [Delete a Node Without Access to the Head](06-advanced-patterns/delete-given-node-without-head.md)
7. [LRU Cache](06-advanced-patterns/lru-cache.md)

**Checkpoint:** Explain why an LRU cache uses a hash map for lookup and a doubly linked list for recency updates.

## Final mastery test

Choose one unseen linked-list problem and, before coding:

- Identify the data structure variant (singly, doubly, random-pointer or multilevel).
- State the pattern and the invariant that makes it correct.
- Decide whether a dummy node, extra storage or a second pass is needed.
- Write time and auxiliary-space complexity separately.
- Test empty, single-node, boundary and adversarial cases.
