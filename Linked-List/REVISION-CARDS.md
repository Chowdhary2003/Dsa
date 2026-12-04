# Revision Cards

Use these as active-recall prompts. Read the prompt first, explain the solution from memory, then open the linked note only to check gaps.

## Foundations

| Problem | Pattern | Recall prompt | Edge cases to test |
|---|---|---|---|
| [Construct a Linked List from an Array](01-foundations/construct-singly-list.md) | tail construction | Can you build the list in one pass without repeatedly scanning from the head? | Empty array; one element; preserving input order. |
| [Delete the Xth Node](01-foundations/delete-xth-node.md) | position-based traversal | How do you reach the predecessor of a 1-based position? | Delete head; delete tail; invalid or out-of-range position; empty list. |
| [Deletion of a Node](01-foundations/delete-head-or-tail.md) | head/tail removal | Why does deleting the head differ from deleting the tail in a singly linked list? | Empty list; single node; deleting head; deleting tail. |
| [Inserting a Node](01-foundations/linked-list-insertion-operations.md) | head/tail/after-node insertion | For each insertion, which links must be assigned before changing the existing chain? | Empty list; insert at head; append to tail; null previous node; tail pointer availability. |
| [Length of a Linked List](01-foundations/length-of-linked-list.md) | linear traversal | Which pointer advances, and what condition ends the count? | Empty list; one node; count the final node exactly once. |
| [Search an Element](01-foundations/search-linked-list.md) | linear search | How do you distinguish “found” from reaching the end? | Empty list; key at head or tail; key absent; duplicates if allowed. |

## Pointer Techniques

| Problem | Pattern | Recall prompt | Edge cases to test |
|---|---|---|---|
| [Delete the Middle Node](02-pointer-techniques/delete-middle-node.md) | slow/fast plus predecessor | Why must you retain the node immediately before slow? | Empty list; one node; two nodes; odd and even lengths. |
| [Detect a Loop in a Linked List](02-pointer-techniques/detect-loop-floyd-variant.md) | Floyd cycle detection | Why does a one-step/two-step pointer pair eventually meet inside a cycle? | Empty list; one node without a loop; self-loop; cycle near head. |
| [Detect and Remove a Loop](02-pointer-techniques/detect-and-remove-loop.md) | Floyd detection plus cycle break | After finding the cycle, how do you locate the cycle predecessor whose next must be null? | No cycle; loop begins at head; self-loop; cycle with a non-empty prefix. |
| [Intersection of Two Linked Lists](02-pointer-techniques/intersection-of-two-lists.md) | pointer switching | Why does switching each pointer to the other head equalize the total distance? | No intersection; same head; different lengths; intersection at head or tail. |
| [Length of a Loop](02-pointer-techniques/length-of-loop.md) | cycle meeting point and one full lap | After the pointers meet, how do you count exactly one trip around the cycle? | No cycle; self-loop (length 1); longer cycle. |
| [Linked List Cycle](02-pointer-techniques/linked-list-cycle.md) | Floyd cycle detection | What must be checked before advancing fast by two links? | Empty list; one node; no cycle; self-loop; cycle at an interior node. |
| [Linked List Cycle II](02-pointer-techniques/linked-list-cycle-ii.md) | Floyd cycle entry phase | Derive the distance relationship between the head, entry point and meeting point. | No cycle; cycle begins at head; non-zero prefix; self-loop. |
| [Middle of the Linked List](02-pointer-techniques/middle-of-linked-list.md) | slow and fast pointers | What middle does the chosen loop condition return when the list length is even? | One node; two nodes; odd length; even length. |
| [Node Where the Cycle Begins](02-pointer-techniques/cycle-entry-node-variant.md) | Floyd cycle entry phase | After slow and fast meet, why does resetting one pointer to head locate the entry? | No cycle; cycle begins at head; non-zero prefix; self-loop. |
| [Remove Nth Node From End](02-pointer-techniques/remove-nth-from-end.md) | fixed pointer gap and dummy node | Why move fast n+1 links from a dummy node before moving both pointers? | Remove head; n equals list length; one node; valid n is assumed by the source solution. |

## Reversal and Reordering

| Problem | Pattern | Recall prompt | Edge cases to test |
|---|---|---|---|
| [Group Nodes by Position Parity](03-reversal-and-reordering/group-by-position-parity.md) | stable odd/even index chains | How do you preserve order within the odd-indexed and even-indexed chains? | Empty list; one node; two nodes; odd/even total length. |
| [Palindrome Linked List](03-reversal-and-reordering/palindrome-linked-list.md) | find middle, reverse half, compare | How do you compare mirrored values without using an array? | Empty list; one node; even/odd length; mismatch at first or last comparison. |
| [Partition Nodes by Value Parity](03-reversal-and-reordering/partition-by-value-parity.md) | stable even/odd value chains | How is partitioning by node value different from grouping by node position? | All even; all odd; alternating values; preserve order within both groups. |
| [Reverse a Linked List](03-reversal-and-reordering/reverse-singly-linked-list.md) | iterative pointer reversal; recursive variant | What must be saved before overwriting current.next? | Empty list; one node; two nodes; preserve the next node before rewiring. |
| [Reverse Nodes in K-Group](03-reversal-and-reordering/reverse-k-group.md) | bounded group reversal | How do you verify a complete group exists before reversing it? | k = 1; k larger than list length; incomplete final group; empty list. |
| [Rotate a Linked List](03-reversal-and-reordering/rotate-list.md) | tail-to-head ring and cut | Why reduce k modulo the list length before choosing the new tail? | Empty list; one node; k = 0; k multiple of length; k greater than length. |
| [Swap Nodes in Pairs](03-reversal-and-reordering/swap-nodes-in-pairs.md) | dummy node and local pointer rewiring | Which three links reconnect the previous part, second node, and first node? | Empty list; one node; odd count; even count; ensure dummy node is not heap-allocated unnecessarily. |

## Sorting and Merging

| Problem | Pattern | Recall prompt | Edge cases to test |
|---|---|---|---|
| [Insertion Sort in a Linked List](04-sorting-and-merging/insertion-sort-linked-list.md) | sorted prefix and insertion scan | What part of the list is guaranteed sorted after each outer iteration? | Empty list; already sorted; reverse sorted; duplicate values. |
| [Merge Two Sorted Lists](04-sorting-and-merging/merge-two-sorted-lists.md) | two-pointer merge with dummy head | How do you append the remaining suffix once one input list is exhausted? | Either list empty; equal values; disjoint ranges; both empty. |
| [Sort a Linked List of 0s, 1s and 2s](04-sorting-and-merging/sort-linked-list-012.md) | frequency count and value rewrite | Why is counting values sufficient when only 0, 1 and 2 are allowed? | Only one distinct value; missing one category; all three categories; verify values are within 0..2. |
| [Sort the Linked List](04-sorting-and-merging/sort-linked-list-merge-sort.md) | linked-list merge sort | How do slow/fast pointers split the list into two disconnected halves? | Empty list; one node; two nodes; duplicates; negative values. |

## Doubly and Multilevel Lists

| Problem | Pattern | Recall prompt | Edge cases to test |
|---|---|---|---|
| [Construct a Doubly Linked List from an Array](05-doubly-and-multilevel/construct-doubly-list.md) | tail construction with prev links | When appending a node, which forward and backward links must agree? | Empty array; one element; head.prev is null; tail.next is null. |
| [Delete All Occurrences of a Key in a DLL](05-doubly-and-multilevel/delete-key-all-occurrences-dll.md) | safe traversal while deleting | Why should you save the next pointer before deleting the current node? | Key absent; all nodes match; consecutive matches; head/tail matches. |
| [Delete at a Given Position in a DLL](05-doubly-and-multilevel/delete-position-dll.md) | reconnect prev and next | How do you reconnect both neighbours before freeing the target node? | Empty list; delete head; delete tail; delete middle; out-of-range position. |
| [Find Pairs with a Given Sum in a DLL](05-doubly-and-multilevel/pairs-with-sum-dll.md) | two pointers from both ends | How do head and tail pointers move relative to the target sum? | No pair; one pair; duplicates/positive distinct-value constraints; stop when pointers meet or cross. |
| [Flatten a Multilevel Linked List](05-doubly-and-multilevel/flatten-multilevel-linked-list.md) | pairwise merge or min-heap k-way merge | What is the difference between merging lists one at a time and performing a k-way heap merge? | Empty structure; one child list; many lists; duplicate values; output must use child/bottom links. |
| [Insert at a Given Position in a DLL](05-doubly-and-multilevel/insert-after-position-dll.md) | four-link insertion | Which four pointer assignments are needed for an insertion between two nodes? | Insert at head; insert after tail; empty list; out-of-range position; confirm the source uses p = 0 for head insertion. |
| [Remove Duplicates from a Sorted DLL](05-doubly-and-multilevel/remove-duplicates-sorted-dll.md) | adjacent duplicate removal | Why are duplicates adjacent when the input is sorted? | No duplicates; all equal; duplicate run at head or tail; ensure prev/next consistency. |
| [Reverse a Doubly Linked List](05-doubly-and-multilevel/reverse-doubly-linked-list.md) | swap next and prev links | After swapping next and prev at each node, how do you identify the new head? | Empty list; one node; two nodes; verify both directions. |

## Advanced Patterns

| Problem | Pattern | Recall prompt | Edge cases to test |
|---|---|---|---|
| [Add 1 to a Number Represented as a Linked List](06-advanced-patterns/add-one-to-number-list.md) | reverse, propagate carry, reverse back | Why does reversing make least-significant-digit carry propagation straightforward? | No carry; carry stops midway; all digits are 9; empty input if permitted. |
| [Add Two Numbers](06-advanced-patterns/add-two-numbers.md) | digit-wise addition with carry | What keeps the loop running after both input lists end? | Different lengths; carry at the final digit; zero; all digits are 9. |
| [Append Nodes (Skip M, Sum N)](06-advanced-patterns/skip-and-sum-groups.md) | alternating skip and aggregate groups | At each stage, are you skipping m nodes or summing the next n nodes? | Incomplete final group; no remaining sum group; n or m equal to zero; source statement is inferred and has no supplied tests. |
| [Clone a List with Next and Random Pointers](06-advanced-patterns/clone-random-pointer-list-variant.md) | hash map from original to clone | Why must every random link in the clone point to a cloned node? | Empty list; null random pointers; self-random pointer; multiple nodes share one random target. |
| [Copy List with Random Pointer](06-advanced-patterns/copy-list-with-random-pointer.md) | hash map from original to clone | Why are clone nodes created in one pass before assigning random links in a second pass? | Empty list; null random pointers; self-random pointer; random pointer to an earlier or later node. |
| [Delete a Node Without Access to the Head](06-advanced-patterns/delete-given-node-without-head.md) | copy successor value and bypass successor | Why is the guarantee that the target is not the tail essential? | Target is middle; target is second-last; tail case is unsupported by this technique. |
| [LRU Cache](06-advanced-patterns/lru-cache.md) | hash map plus doubly linked list | Which structure finds a key, and which structure maintains recency order? | Cache miss; update existing key; eviction after access; capacity is positive per the source problem. |

## Self-check after each card

- Can I explain the invariant without looking at the code?
- Can I write the pointer updates without losing access to the remaining list?
- Can I justify the time and auxiliary-space complexity?
- Can I solve at least one boundary case by hand?
