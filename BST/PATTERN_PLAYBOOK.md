# BST Pattern Playbook

## 1. Search by ordering

**Invariant:** all keys in the left subtree are smaller; all keys in the right subtree are larger (for a strict BST).

Use this to search, find minimum/maximum, compute floor/ceil, insert, and find the split point for LCA. Each step follows at most one branch, so the work is `O(h)`, where `h` is tree height. A balanced tree gives logarithmic height; a skewed tree can make it linear.

## 2. In-order traversal gives sorted order

**Invariant:** in-order visits `left → node → right`, yielding ascending keys in a BST.

Applications: kth smallest, successor/predecessor reasoning, and a forward iterator. Reverse in-order (`right → node → left`) yields descending order and supports kth largest. An explicit stack stores the path and typically uses `O(h)` auxiliary space.

## 3. Bounds carried down the recursion

**Invariant:** every node must satisfy the complete range imposed by all its ancestors, not merely compare correctly with its direct parent.

Use lower/upper bounds for validation and for constructing a BST from preorder. Be careful with `INT_MIN`/`INT_MAX`, inclusive versus exclusive bounds, and duplicate-key policy. Avoid `value - 1` / `value + 1` boundary arithmetic when it can overflow.

## 4. Delete by reconnecting subtrees

Classify the target node: (a) leaf, (b) one child, or (c) two children. In case (c), replace its key with the in-order successor (minimum of right subtree) or predecessor (maximum of left subtree), then delete that replacement node from its original location. Return the possibly changed subtree root.

## 5. Two pointers over a BST

Two controlled iterators can expose the next-smallest and next-largest values. Advance the left iterator when the sum is too small, and the right iterator when too large; stop when the iterators meet or cross. Check that the two values come from distinct nodes. A hash-set DFS is a simpler alternative with `O(n)` extra storage.

## 6. Detect swapped keys

If exactly two node values are swapped, the in-order sequence is no longer sorted. Track the previous visited node and identify one or two descending adjacent pairs. The first misplaced node is the previous node at the first inversion; the second is the current node at the last inversion. Swap values after traversal.

## 7. Tree construction and transformation

- Sorted array → balanced BST: choose a midpoint and recurse on left/right ranges.
- Preorder → BST: consume values in preorder while respecting an upper bound (and, depending on the formulation, a lower bound).
- Sorted doubly linked list → balanced BST: maintain an in-order cursor or use a divide-and-conquer conversion; clarify whether the conversion is truly in-place and how links are repurposed.

## Complexity reminder

Let `n` be node count and `h` be height. Do not write `O(log n)` without a balance assumption. Recursive traversals can use `O(h)` call-stack space; a skewed BST has `h = O(n)`.
