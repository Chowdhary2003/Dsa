# Contributing to This Repository

Keep the repository easy to search, understand and revise. Add a problem only when it belongs to linked lists.

## File placement

Choose the folder by the main technique, not by the platform that published the question:

- `01-foundations` — construction, traversal, search, basic insertion/deletion.
- `02-pointer-techniques` — slow/fast pointers, pointer gaps, cycles and intersections.
- `03-reversal-and-reordering` — reversal, rotation, partition and in-place rearrangement.
- `04-sorting-and-merging` — merge, insertion sort and merge sort.
- `05-doubly-and-multilevel` — doubly linked and multilevel linked lists.
- `06-advanced-patterns` — random pointers, arithmetic, custom patterns and design problems.

## Naming rules

- Use a descriptive title in Title Case in the frontmatter.
- Name the file with the unique metadata ID in lowercase kebab-case (`problem-id.md`).
- Prefer `Linked List`, `Doubly Linked List`, `Cycle`, `Reverse`, `Merge` consistently.
- Distinguish parity by **position** from parity by **value**.
- Avoid unexplained abbreviations and spelling variations.

## Required metadata

Every problem note starts with YAML frontmatter containing: `id`, `title`, `category`, `pattern`, `difficulty`, `time_complexity`, `auxiliary_space`, `review_status` and `tags`.

Use a unique lowercase kebab-case `id`. Difficulty is an editorial estimate. Set `review_status` to `needs-local-validation` until the exact judge signature and constraints have been tested.

## Required note content

Use the [problem template](templates/PROBLEM-TEMPLATE.md). At minimum, include the exact problem statement, constraints/assumptions, complexity, code and representative test cases. Add a short invariant, common pitfalls and edge cases so the note can be revised without rereading a long explanation.

## Code conventions

- Label snippets as `cpp` and include required standard headers when the snippet is intended to compile independently.
- State whether `Node`/`ListNode` is supplied by the platform or defined in the note.
- Prefer `nullptr`, meaningful pointer names and explicit edge-case handling.
- Separate auxiliary space from output space.
- Do not claim a snippet was tested unless it was actually compiled/run against the stated interface.

## Before committing

Run:

```bash
python3 tools/validate_repo.py
g++ -std=c++17 -Wall -Wextra -pedantic tests/smoke_test.cpp -o /tmp/linked-list-smoke && /tmp/linked-list-smoke
```

The smoke test covers only selected updated examples; it is not a full C++ test suite. Also verify that each local link opens and that the code matches the original prompt constraints.
