# BST Learning Roadmap

Use this as a suggested sequence, not a claim that every platform teaches BSTs in the same order. Work through a phase only after you can explain its invariant without reading the code.

## Phase 1 — Build the BST mental model

Start with the strict ordering property: every key in a node’s left subtree is smaller, every key in its right subtree is larger (unless the specific problem defines a different duplicate policy). Understand why in-order traversal produces sorted order.

Suggested notes: [Search](01_Core_Operations/Search%20in%20a%20Binary%20Search%20Tree.md), [Find min](01_Core_Operations/Find%20min.md), [Find max](01_Core_Operations/Find%20max.md).

## Phase 2 — Search-path operations

Practice how each comparison discards one subtree. Cover [Ceil](01_Core_Operations/Ceil%20in%20BST.md), [Floor](01_Core_Operations/Floor%20in%20BST.md), [Insert](01_Core_Operations/Insert%20into%20a%20Binary%20Search%20Tree.md), and both [deletion variants](01_Core_Operations/Delete%20Node%20in%20a%20BST.md).

Focus: handle the empty tree, missing key, root deletion, zero/one/two children, and a skewed tree.

## Phase 3 — Exploit sorted traversal

Study [BST Iterator](02_Order_Statistics_and_Traversal/Binary%20Search%20Tree%20Iterator.md), [Kth Smallest](02_Order_Statistics_and_Traversal/Kth%20Smallest%20Element%20in%20a%20BST.md), [Kth Largest & Smallest](02_Order_Statistics_and_Traversal/Kth%20largest%20%26%20smallest%20element.md), and predecessor/successor notes.

Focus: iterative stacks, early stopping, reverse in-order traversal, and amortized iterator cost.

## Phase 4 — Use two ordered views

Compare [Pair with given target](05_Search_Pairs_and_Relationships/Pair%20with%20given%20target.md) and [Two Sum IV](05_Search_Pairs_and_Relationships/Two%20Sum%20IV.md). One uses ascending and descending in-order traversals; the other uses a hash set. Learn the space/time trade-off and how to avoid using the same node twice.

## Phase 5 — Validate and repair structure

Study [Validate BST](04_Validation_and_Recovery/Validate%20Binary%20Search%20Tree.md), [Check if Bt is bst](04_Validation_and_Recovery/Check%20if%20Bt%20is%20bst.md), and the two recovery notes. Focus on **global bounds**, not just parent-child comparisons, and on the two-inversion pattern in an in-order sequence when exactly two values were swapped.

## Phase 6 — Construct and transform

Cover [BST from preorder](03_Construction_and_Conversion/Construct%20Binary%20Search%20Tree%20from%20Preorder%20Traversal.md), [balanced BST from sorted array](03_Construction_and_Conversion/Construct%20Bst%20from%20Array.md), [sorted DLL conversion](03_Construction_and_Conversion/In-place%20conversion%20of%20Sorted%20DLL%20to%20Balanced%20BST.md), and [Merge 2 Bst](03_Construction_and_Conversion/Merge%202%20Bst.md). Verify input ordering, balance requirements, memory ownership, and whether a merge must preserve every node.

## Phase 7 — Advanced reasoning

Finish with [LCA](05_Search_Pairs_and_Relationships/Lowest%20Common%20Ancestor%20of%20a%20Binary%20Search%20Tree.md), [Largest BST in a binary tree](06_Advanced_BST_and_Binary_Tree/Find%20Largest%20Bst.md), and [Populate next right pointers](06_Advanced_BST_and_Binary_Tree/Populate%20next%20right%20pointers.md). The last problem is an adjacent binary-tree problem rather than a BST-ordering problem.

## Mastery checkpoint

For every note, be able to: (1) state the invariant, (2) explain why a subtree can be skipped, (3) dry-run a small example, (4) state time and auxiliary space in terms of `h` and `n`, and (5) name at least two edge cases. Then solve it again from a blank editor after a delay.
