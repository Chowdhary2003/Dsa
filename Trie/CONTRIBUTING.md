# Contributing to This Repository

## Adding a problem

1. Add a C++17 self-contained header under the matching `solutions/` pattern folder.
2. Put the explanation in `problems/` using `templates/PROBLEM_TEMPLATE.md`.
3. Add the problem to `README.md`, `LEARNING_PATH.md`, and both progress trackers.
4. Add tests to `tests/smoke_tests.cpp`.
5. Update `SOLUTION_REVIEW.md` or `CHANGELOG.md` when behavior or assumptions change.

## Before committing

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Also check Markdown links and make sure the note's stated complexity matches the implementation.
