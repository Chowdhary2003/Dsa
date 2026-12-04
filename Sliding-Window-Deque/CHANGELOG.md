# Changelog

## 2026-12-04 — Repository restructure

- Moved the 15 original notes into five pattern-based folders.
- Rebuilt the root README as a navigable index and added a learning path, pattern map, revision workflow, and tracker.
- Standardized every note with recognition cues, a core idea, an invariant, a worked example, complexity, assumptions, active-recall prompts, and a revision log.
- Preserved all original problem statements and test cases where present.
- Added defensive checks for invalid fixed-window sizes, zero-capacity deque construction, invalid deque insertion capacity, and invalid exact-k parameters.
- Corrected odd-number detection to `num % 2 != 0`, which also handles negative odd integers in C++.
- Made the anagram-search routine reject invalid lengths and non-uppercase inputs rather than indexing outside its 26-entry frequency arrays.
- Added Markdown integrity and C++17 syntax-check scripts, plus a GitHub Actions workflow.

## Verification scope

The repository checker validates Markdown structure, links, required sections, problem count, and code-fence balance. The snippets are platform-style and not all have standalone `main()` functions; automated integrity checks do not constitute exhaustive compilation or proof of algorithmic correctness.
