# Contributing to the problem library

## Add a problem

1. Choose the single best primary topic folder. Mention cross-cutting patterns in the note rather than duplicating the file.
2. Copy [`templates/PROBLEM_TEMPLATE.md`](templates/PROBLEM_TEMPLATE.md).
3. Keep the exact problem constraints and expected function signature. Link the original source when known.
4. Add a readable C++ code fence (`cpp`) and preserve alternate approaches under separate headings.
5. Add the problem to `study/REVISION_TRACKER.csv` with `unassessed` status.
6. Update the topic folder's `README.md` and run the repository audit.

## Update an existing solution

- Preserve a known-good version when experimenting; label alternatives by approach and complexity.
- Do not overwrite platform-specific signatures with a generic signature unless the note explicitly explains the conversion.
- Add edge cases that exposed a bug.
- Re-check the complexity after changing the code.
- Update the tracker and mistake log after a closed-book review.

## Naming and formatting

- Use descriptive `Title Case.md` filenames.
- Start each note with YAML frontmatter: `title`, `topic`, `language`, `review_status`, and `content_status`.
- Use `##` headings and fenced `cpp` blocks for C++ implementations.
- Keep one canonical note per problem; cross-link related variants rather than copying entire solutions.
- Avoid stating a difficulty or complexity unless it has been checked against the actual implementation and constraints.

## Validate

Run `python scripts/audit_repository.py` from the repository root. Fix broken links, unbalanced code fences, or missing metadata before committing.
