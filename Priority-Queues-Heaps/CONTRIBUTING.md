# Contributing to This Personal DSA Repository

The goal is to keep each note searchable, testable and useful for revision.

## Add a new problem

1. Choose the appropriate topic folder.
2. Use a lowercase kebab-case filename.
3. Add the YAML metadata block shown below.
4. Preserve the exact source problem statement separately from your own inferred summary.
5. Include the approach, invariant, complexity, C++ implementation and edge-case tests.
6. Add an active-recall question at the end.
7. Add the problem to `README.md`, `STUDY-ROADMAP.md`, `REVISION-CARDS.md` and `PROGRESS.md`.
8. Run `python3 scripts/validate_repository.py`.

## Metadata fields

- `id`: unique stable slug.
- `topic`: category folder.
- `pattern`: principal technique.
- `difficulty`: Easy / Medium / Hard (personal estimate).
- `language`: language used in saved solution.
- `source-preserved`: true when the source body was retained.
- `review-status`: `unreviewed`, `review-needed`, or `verified`.

## Code quality checklist

- [ ] Required headers are explicit.
- [ ] Namespaces are explicit or intentionally declared.
- [ ] Input constraints and indexing are clear.
- [ ] Empty, singleton, duplicate and boundary inputs are considered.
- [ ] Integer overflow has been considered.
- [ ] Time and auxiliary-space complexity define their variables.
- [ ] Code compiles under the stated standard, or is labeled as judge-format pseudocode.
- [ ] At least one test targets a common implementation mistake.

Use `templates/PROBLEM-TEMPLATE.md` for new notes.
