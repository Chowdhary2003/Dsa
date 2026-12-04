# Binary Search Trees — DSA Repository

**26 problem notes** organized into six learning-oriented sections.

This repository is designed as a durable place to store solutions, understand BST patterns, and revisit problems over time. The original problem-note contents—including code blocks and image references—are preserved byte-for-byte. Repository guidance, indexes, and tracking tools are additive.

## Quick start

1. Read the [BST invariants and pattern playbook](PATTERN_PLAYBOOK.md).
2. Follow the [learning roadmap](LEARNING_ROADMAP.md) in order, or use the topic indexes below.
3. After solving a problem, update [revision tracker](REVISION_TRACKER.csv) and record mistakes in [MISTAKE_LOG.md](MISTAKE_LOG.md).
4. Revisit problems using the [spaced-repetition system](REVISION_SYSTEM.md).

## Topic index

- [Core operations](./01_Core_Operations/README.md) — 8 notes
- [Order statistics and traversal](./02_Order_Statistics_and_Traversal/README.md) — 5 notes
- [Construction and conversion](./03_Construction_and_Conversion/README.md) — 4 notes
- [Validation and recovery](./04_Validation_and_Recovery/README.md) — 4 notes
- [Pair search and relationships](./05_Search_Pairs_and_Relationships/README.md) — 3 notes
- [Advanced BST and adjacent binary-tree problems](./06_Advanced_BST_and_Binary_Tree/README.md) — 2 notes

## Repository tools

| Resource | Use |
|---|---|
| [Learning roadmap](LEARNING_ROADMAP.md) | Suggested order from fundamentals to advanced patterns |
| [Pattern playbook](PATTERN_PLAYBOOK.md) | Recognize the invariants behind common BST problems |
| [Revision system](REVISION_SYSTEM.md) | D1 / D3 / D7 / D14 / D30 review cadence |
| [Revision tracker](REVISION_TRACKER.csv) | Track status, confidence, and next review date |
| [Mistake log](MISTAKE_LOG.md) | Capture bugs, wrong assumptions, and lessons |
| [Problem template](templates/PROBLEM_TEMPLATE.md) | Consistent format for future notes |
| [Content audit](CONTENT_AUDIT.md) | Preservation checks and notes needing careful review |
| [Audit script](tools/audit_repository.py) | Check hashes, links, code fences, and inventory |
| [Contributing guide](CONTRIBUTING.md) | Rules for adding or updating notes |

## Important conventions

- **BST height matters.** Most search-style operations are `O(h)`: `O(log n)` for a balanced tree and `O(n)` for a skewed tree.
- **State the duplicate-key policy.** Some snippets assume distinct keys; the repository does not impose one policy on every judge-specific problem.
- **Keep judge signatures intact.** `Node`, `TreeNode`, `BinaryTreeNode`, `data`, and `val` vary across platforms.
- **Do not infer correctness from preservation.** The original code was preserved, not independently compiled or proved correct. See the content audit for specific review flags.
- **Keep one canonical note per problem variant.** Related solutions can coexist; explain how their assumptions differ rather than deleting one.

## Validation

Run `python tools/audit_repository.py` from the repository root. GitHub Actions runs the same audit on pushes and pull requests.

---

<sub>Original uploaded index retained at [archive/ORIGINAL_README.md](archive/ORIGINAL_README.md).</sub>
