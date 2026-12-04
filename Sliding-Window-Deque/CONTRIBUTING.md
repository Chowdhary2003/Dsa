# Contributing to This Repository

## Add a problem

1. Choose the narrowest matching pattern folder. If it does not fit, add a new folder only after documenting its pattern in `PATTERN_MAP.md`.
2. Create one Markdown note from `PROBLEM_TEMPLATE.md`.
3. Keep one canonical solution per problem. Link alternative approaches from that note instead of creating near-duplicate files.
4. Update `README.md`, `LEARNING_PATH.md`, and `REVISION_TRACKER.md`.
5. Run `python tools/check_repository.py`.

## Code-note standards

- State the input domain, constraints, indexing convention, and invalid-input behavior.
- Prefer a copy-paste-ready C++ snippet with required headers and namespace qualifiers.
- Explain the invariant before explaining individual lines.
- Distinguish auxiliary space from output space.
- Do not claim a platform, difficulty, or source URL unless it has been verified.
- Mark any inferred problem statement as inferred.

## Editing an existing solution

Keep the original algorithmic approach unless a correctness or robustness issue is identified. Record non-trivial changes in `CHANGELOG.md`; add a regression example for every bug fix. Avoid cosmetic rewrites that make comparison with the source harder.
