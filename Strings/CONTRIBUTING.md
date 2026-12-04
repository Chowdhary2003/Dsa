# Contributing to This Repository

This repository is designed for fast retrieval and effective revision. Keep each problem self-contained and consistent.

## Add a problem

1. Add a study note under the closest `problems/<category>/` directory using `templates/PROBLEM_TEMPLATE.md`.
2. Add exactly one maintained C++17 solution under the matching `solutions/<category>/` directory.
3. Add the problem to `PROGRESS.csv` and the relevant category index.
4. Include normal, boundary, and adversarial examples.
5. Run the validation commands in the root README.

## Code conventions

- Use C++17 unless the problem explicitly requires another standard.
- Include only the standard headers needed by the file.
- Use descriptive names for pointers, bounds, and counters.
- Prefer `const string&` for read-only string arguments.
- Use `unsigned char` when indexing byte-frequency arrays or passing bytes to `<cctype>` functions.
- State alphabet and input-format assumptions explicitly.
- Check overflow before multiplying or adding when parsing unbounded digit strings.
- Keep platform-specific `class Solution` names isolated in separate files.
- Do not add `main()` to a stored solution snippet.

## Study note requirements

Every note should have: problem statement, recognition cue, core idea, invariant, complexity, edge cases, recall check, and a link to its `.cpp` file.

## Naming

Use lowercase kebab-case for both problem and solution filenames. Preserve original wording and source files in `source-notes/` rather than using source filenames as the new organization.

## Changes to an existing solution

When changing an algorithm, update the note's complexity, assumptions, and edge cases. Add a regression test for the bug or boundary that motivated the change.
