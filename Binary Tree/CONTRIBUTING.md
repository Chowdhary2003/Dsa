# Contributing to the Binary Tree Notes

## Add a problem

1. Put it in the most relevant pattern folder.
2. Start from `templates/PROBLEM.md`.
3. Preserve the exact problem contract and platform signature.
4. Include at least one clear implementation and explain any alternative approach.
5. State time and auxiliary-space complexity separately.
6. Record constraints and assumptions: unique values, perfect/complete shape, target existence, mutation, and ownership.
7. Add tests for empty, singleton, skewed, balanced, and tie cases where relevant.
8. Add the new note to `INDEX.md`, `ROADMAP.md` (if appropriate), and `PROGRESS.md`.

## C++ style

- Use C++17 unless the judge requires otherwise.
- Prefer explicit headers to `bits/stdc++.h`.
- Prefer `nullptr`, `const` references for read-only arrays, and `std::` qualification.
- Use descriptive names for horizontal distance, depth, index, and recursion return values.
- Do not mix node-count and edge-count definitions of height.
- Explain destructive pointer changes and whether the original tree is preserved.
- Avoid undocumented assumptions about duplicate values or target presence.

## Before merging

```bash
python3 scripts/validate_repo.py
python3 scripts/check_cpp_snippets.py
```

Review compiler diagnostics manually: some platform snippets intentionally depend on a judge-provided `TreeNode`, `Node`, or `BinaryTreeNode<T>` definition.
