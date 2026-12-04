# Contributing to this personal DSA repository

## Add a problem note

1. Put the note in the closest topic folder and add it to that folder's `README.md` and `REVISION_TRACKER.csv`.
2. Use `templates/PROBLEM_TEMPLATE.md` as a starting point.
3. Keep the platform's exact function signature and clearly state judge-provided types/includes.
4. State duplicate-key behavior, mutation requirements, and assumptions.
5. Analyze time in terms of node count `n` and height `h`; do not assume balance unless guaranteed.
6. Include edge cases and a compact dry run.
7. Link related variants rather than silently replacing or deleting them.

## Update a solution

- Preserve the previous approach in a short alternatives section when it is pedagogically useful.
- Explain why the new approach is better or what limitation it addresses.
- Add a regression case for every bug fixed.
- Update the content audit if a previously flagged concern is resolved.

## Validate

Run `python tools/audit_repository.py` from the repository root before committing.
