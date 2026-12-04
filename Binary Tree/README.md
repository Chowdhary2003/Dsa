# Binary Trees — Learning & Revision Repository

A focused C++ repository for storing, understanding, practising, and revising binary-tree problems.

**39 problem notes · 5 topic groups · C++17-oriented snippets**

## Start here

1. Read the [learning roadmap](ROADMAP.md) to follow a sensible order.
2. Use the [problem index](INDEX.md) to jump to a problem or pattern.
3. Solve from the problem statement before opening the code.
4. Record attempts in [progress](PROGRESS.md) and schedule re-solves with [revision](REVISION.md).
5. Use [code review notes](CODE_REVIEW.md) to understand corrections and remaining assumptions.

## Repository map

```text
Binary-Tree/
├── 01-traversals/                         # DFS orders and Morris traversal
├── 02-level-order-and-views/              # BFS, views, width, coordinates
├── 03-properties-and-dfs/                 # Height, balance, paths, tree checks
├── 04-construction-and-transformation/    # Build, serialize, flatten, rewire
├── 05-advanced-patterns/                  # LCA, distance-K, cameras, complete trees
├── templates/                             # Consistent problem/revision note templates
├── scripts/                               # Repository and snippet checks
├── INDEX.md
├── ROADMAP.md
├── PROGRESS.md
├── REVISION.md
├── CODE_REVIEW.md
├── SNIPPET-CHECK.md
├── CONTRIBUTING.md
└── CHANGELOG.md
```

## Recommended problem-solving loop

- **Recall:** state the traversal order, invariant, and base cases without looking.
- **Plan:** write the recursive recurrence or queue/stack state first.
- **Solve:** code independently, then compare with the stored implementation.
- **Verify:** dry-run empty, single-node, skewed, and balanced examples where applicable.
- **Explain:** write why the complexity is correct and what assumptions the algorithm needs.
- **Revise:** re-solve on days 1, 3, 7, 14, and 30.

## Note format

Each problem begins with a **study card** containing its pattern, core idea, a common pitfall, active-recall prompts, and a revision log. The original problem description, solution material, and external test-image references are retained below it. Corrections made during migration are explicitly called out.

## Code conventions

- Target **C++17** unless a platform requires a different signature.
- Prefer explicit standard headers over `bits/stdc++.h` in reusable code.
- Use `nullptr`, `std::` qualification, and clear helper names.
- State whether height is measured in nodes or edges.
- State assumptions such as unique values, complete/perfect shape, and target presence.
- Treat judge-specific `TreeNode` / `Node` definitions as platform contracts, not universal types.

## Validation

Run repository checks from the root:

```bash
python3 scripts/validate_repo.py
python3 scripts/check_cpp_snippets.py
```

The current syntax-check snapshot is recorded in [SNIPPET-CHECK.md](SNIPPET-CHECK.md): 44 candidate C++ blocks compile with `g++ -std=c++17 -fsyntax-only`. This checks syntax only, not runtime behavior or algorithmic correctness.

## Source preservation

The uploaded archive is preserved at [`archive/source-original.zip`](archive/source-original.zip). Migrated notes keep the original material, with explicit corrections and clarifications added where a concrete issue was identified.
