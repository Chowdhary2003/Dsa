# Code Review Notes

This file records repository-specific caveats. It does not replace running a snippet against the exact platform prompt.

## Improvements applied

1. **Pair swapping:** changed the temporary dummy node from heap allocation to a stack object. The original allocated `dummy` with `new` and never deleted it; the updated version avoids that leak.
2. **Flattening complexity:** separated the recursive pairwise-merge and min-heap k-way-merge complexity claims. They are different algorithms and must not share one complexity label.
3. **Flattening includes:** added the explicit `<vector>` include used by the `std::priority_queue` declaration.
4. **Naming:** corrected inconsistent spelling and clarified two ambiguous parity titles. The note content remains in place.
5. **Metadata and navigation:** added consistent frontmatter, kebab-case filenames, categories, indexes, revision prompts and a link/Markdown validator.
6. **Targeted tests:** added a C++17 smoke test for the updated pair-swap and insertion examples; it passes with `-Wall -Wextra -pedantic`. This does not validate the other judge-specific snippets.

## Overlapping notes

These are retained to preserve the source collection and alternative prompt wording. They cover substantially the same core technique; learn one implementation deeply and use the second to compare constraints and signatures.

| Notes | Overlap |
|---|---|
| [Detect a Loop in a Linked List](02-pointer-techniques/detect-loop-floyd-variant.md) and [Linked List Cycle](02-pointer-techniques/linked-list-cycle.md) | Both use Floyd's slow/fast pointers to detect a cycle. |
| [Node Where the Cycle Begins](02-pointer-techniques/cycle-entry-node-variant.md) and [Linked List Cycle II](02-pointer-techniques/linked-list-cycle-ii.md) | Both implement the Floyd cycle-entry phase. |
| [Clone a List with Next and Random Pointers](06-advanced-patterns/clone-random-pointer-list-variant.md) and [Copy List with Random Pointer](06-advanced-patterns/copy-list-with-random-pointer.md) | Both use an original-node-to-copy hash map and a second pass to assign links. |

## Items to validate against the original platform prompt

- **Append Nodes (Skip M, Sum N):** the problem statement was inferred from the implementation because the source note had no complete statement or tests. Confirm what `m` and `n` mean, whether zero is allowed, and how a partial final group should behave.
- **Inserting a Node:** normalised the original mixed fragments into four explicit examples. The tail-pointer variant is O(1) only when the caller maintains a valid `tail` pointer across all list mutations.
- **Remove Nth Node From End:** the implementation assumes the prompt guarantees `1 <= n <= list length`. Add validation if using it outside that contract.
- **LRU Cache:** the prompt states positive capacity. A zero-capacity cache would need explicit handling before reading `back()`.
- **Delete a Node Without Access to the Head:** this technique requires the target not to be the tail. It replaces the target's value with its successor's value and bypasses the successor.
- **Insertion at a Given Position in a DLL:** the source examples treat `p = 0` as insertion before the current head, while the prose describes insertion after the p-th node. Confirm indexing semantics from the target platform.
- **Flattening a Multilevel Linked List:** the recursive pairwise merge is worst-case `O(Nk)` time; the heap-based k-way merge is `O(N log k)` time and uses `O(k)` heap space. The note now distinguishes these approaches.

## Validation boundary

The repository validator checks frontmatter presence, unique IDs, Markdown fence balance and local links. It does **not** compile C++ snippets. The collection uses multiple judge-specific node definitions, signatures and constraints, so compilation should be done per problem in the relevant judge harness.
