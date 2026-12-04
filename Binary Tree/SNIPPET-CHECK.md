# Snippet Check Snapshot

Last run: **25 November 2026**

Command:

```bash
python3 scripts/validate_repo.py
python3 scripts/check_cpp_snippets.py
```

Result:

- Repository structure and local Markdown links: **passed** (39 problem notes across 5 topic folders).
- Candidate C++ code blocks: **44 / 44 passed** `g++ -std=c++17 -fsyntax-only`.

This is a syntax check, not a runtime or algorithm-correctness proof. The candidate extractor selects fenced C++ blocks and untagged blocks that look like C++ source. Run problem-specific tests for tree shape, duplicate-value rules, pointer mutation, edge cases, and platform constraints before relying on a solution in production or a judge.
