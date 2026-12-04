# Contributing and Maintaining Notes

## Add a problem

1. Put the note in the best-fitting `problems/` category.
2. Use a lowercase kebab-case filename.
3. Start from [the problem template](templates/PROBLEM_TEMPLATE.md).
4. Add the note to `README.md`, `LEARNING_PATH.md`, and `PROGRESS.md`.
5. Keep the prompt, approach, implementation, complexity, and tests together in one note.
6. Run `python3 scripts/validate_repo.py`.

## Code conventions

- Target **C++17** unless a platform requires another standard.
- Prefer explicit standard-library headers and `std::` qualification.
- Prefer descriptive names for indices, boundaries, and stack/deque state.
- State whether a complexity is worst-case or amortized.
- Include constraints/assumptions when an API depends on them (for example, whether `pop()` may be called on an empty structure).
- Test empty input, one element, duplicates/ties, and boundary values where they apply.
- Avoid copying the same implementation into multiple notes. Link to the canonical note instead.

## Review a solution

A review should distinguish three things:

- **Compilation:** required headers, namespace qualification, language standard, and judge-provided APIs.
- **Correctness:** invariants, tie handling, overflow, empty input, and boundary conditions.
- **Learning quality:** why the algorithm works, complexity, and a recall prompt.

The validator checks repository structure and Markdown hygiene; it does not replace compiling or testing algorithms against the target judge.
