# Content Audit and Review Queue

## Scope

- **26** original BST / adjacent binary-tree problem notes are included.
- Original problem-note files were copied byte-for-byte; `SOURCE_MANIFEST.json` records SHA-256 hashes.
- Existing screenshots / image references remain in their original note bodies.
- C++ snippets have **not** been independently compiled: several rely on judge-provided node definitions, headers, or platform-specific signatures.

## Structure and learning-quality observations

The set includes complete problem statements and examples for some problems, while other notes are solution-first captures with only a generic review-notes section. The new template provides a consistent target format. Existing content was not silently expanded with guessed problem statements or tests.

## Manual review flags — inspect before relying on these snippets

| Note | Reason to review |
|---|---|
| [Check if Bt is bst](04_Validation_and_Recovery/Check%20if%20Bt%20is%20bst.md) | Uses `root->data - 1` / `root->data + 1` and `int` bounds. Boundary values can overflow; compare with the long-long exclusive-bound approach in the separate validation note. |
| [Kth Smallest Element in a BST](02_Order_Statistics_and_Traversal/Kth%20Smallest%20Element%20in%20a%20BST.md) | Uses `-1` as “not found”; that sentinel is ambiguous if `-1` is a valid node value. Also relies on `std::function` and judge-provided declarations. |
| [Find Largest Bst](06_Advanced_BST_and_Binary_Tree/Find%20Largest%20Bst.md) | The subtree-validity checks and min/max propagation deserve a correctness review on cases where a deeper descendant violates the BST range. |
| [Merge 2 Bst](03_Construction_and_Conversion/Merge%202%20Bst.md) | The recursive code links roots based on root-key comparison; verify that it preserves every node and the BST ordering for the full input ranges. The note has no accompanying statement defining the intended merge contract. |
| [Populate next right pointers](06_Advanced_BST_and_Binary_Tree/Populate%20next%20right%20pointers.md) | The implementation advances by `left` and connects `right` to `next->left`; this is specific to a perfect-tree shape. Confirm that the problem guarantees a perfect binary tree. |
| [Fix two nodes of Bst](04_Validation_and_Recovery/Fix%20two%20nodes%20of%20Bst.md) | Shares the recovery pattern with `Recover Binary Search Tree`; compare null handling, includes, node fields, and the exact platform signature. |
| [Recover Binary Search Tree](04_Validation_and_Recovery/Recover%20Binary%20Search%20Tree.md) | Uses `std::function`; the displayed includes do not include `<functional>`. Verify the compilation environment or add the required include in a future edited version. |
| [Kth largest & smallest element](02_Order_Statistics_and_Traversal/Kth%20largest%20%26%20smallest%20element.md) | Contains multiple approaches and an insertion helper in one code block; split and label the variants during a future cleanup, without losing the original. |

## Related variants worth comparing — not automatic duplicates

- `Delete Node in a BST` and `Delete the node with value 'K'` use different judge node types / signatures for the same core deletion cases.
- `Fix two nodes of Bst` and `Recover Binary Search Tree` address the swapped-node recovery pattern.
- `Pair with given target` and `Two Sum IV` solve the BST two-sum family with different traversal / storage trade-offs.
- `Kth Smallest Element in a BST` and `Kth largest & smallest element` overlap on order statistics.
- `Check if Bt is bst` and `Validate Binary Search Tree` are alternate validation implementations with different boundary handling.

## What has not been done

No algorithm was rewritten, no missing statement was invented, no C++ compilation is claimed, and no platform link was inferred. Treat the review flags as a manual queue, not a proof that every other note is bug-free.
