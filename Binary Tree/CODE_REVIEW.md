# Code Review & Verification Notes

This file separates corrections made during migration from assumptions that still need problem-specific confirmation. The source archive is preserved at `archive/source-original.zip`.

## Corrections applied in migrated notes

| Note | Issue in source copy | Migration action |
|---|---|---|
| Balanced Binary Tree | `isBalanced` called `checkHeight`, but only `checkBalanced` existed; `<optional>` was missing for `std::optional`. | Corrected helper call and required headers. |
| All Nodes Distance K | Used `vector`, `queue`, and `unordered_map` without `std::` or a using declaration. | Added `using namespace std;` after the includes. |
| Height | Used `max` without a standard header/qualification. | Added `<algorithm>` and used `std::max`. |
| Binary Tree Maximum Path Sum | Used `std::numeric_limits` without including `<limits>`. | Added `<limits>`. |
| Maximum Width of Binary Tree | Mixed an `int` accumulator with `std::max<int64_t>`. | Changed the accumulator to `std::uint64_t` and made the return conversion explicit. |
| Count Complete Tree Nodes | Used 32-bit `1 << (height - 1)` for level capacity/index bounds. | Changed the shift literal and bounds to 64-bit types. |
| Vertical Order Traversal | Prose said equal-position nodes kept insertion order, while code sorted by value. | Updated the explanation to match the implementation. |
| Top View | Complexity was stated as `O(N)` despite ordered-map operations. | Added a clarification that the implementation is conservatively `O(N log N)`. |
| Children sum property, Mirror, LCA of 3 nodes | Used legacy `NULL` without including a header that defines it. | Replaced it with C++11+ `nullptr`. |

## Assumptions to retain when studying

- **Traversal-based construction:** the map-based solutions assume unique node values and valid, matching traversal arrays.
- **Populating Next Right Pointers:** the supplied implementation assumes a perfect binary tree, as stated in the problem. It is not the arbitrary-tree variant.
- **LCA of 3 nodes:** the original routine does not verify that all three values were found; it relies on the problem's guarantee that they exist.
- **Maximum Width:** the function signature returns `int`; the final width must fit that type. The internal positional indices also have a finite integer range.
- **Morris traversal:** it temporarily modifies right pointers and must finish by removing all threads. Avoid early exits that leave the tree threaded.
- **Binary Tree to CDLL:** after conversion, left/right pointers represent previous/next links, not tree children.
- **Mirror:** the original archive has no statement for this method. Its `leaf` parameter and path-specific behavior remain unverified.
- **Root-to-leaf paths:** the original filename implied root-to-target-node, but the code and statement produce all root-to-leaf paths; the migrated file is renamed accordingly.
- **Inorder-Postorder Construction (Template Variant):** retained as a separate platform-specific template, though it duplicates the core algorithm in the dedicated construction note.

## Checks still worth adding

1. Unit tests for empty, single-node, left-skewed, right-skewed, balanced, and duplicate-value trees where duplicates are permitted.
2. Round-trip tests for serialize/deserialize: `deserialize(serialize(tree))` should preserve values and shape.
3. Pointer-invariant tests for flattening, CDLL conversion, and `next` pointers.
4. Test vertical-order ties where multiple values share the same row and column.
5. Test all-negative values for maximum path sum and a one-node tree for diameter/camera problems.

The repository validator checks structure and local links. The current syntax snapshot is 44/44 candidate blocks compiling under C++17; see `SNIPPET-CHECK.md`. Syntax success is not a runtime or correctness proof.
