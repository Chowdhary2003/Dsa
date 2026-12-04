# Upgrade notes

## What changed

The original repository contained 39 Markdown notes in one flat folder and a single alphabetical-style index. The upgraded repository is organized as a learning notebook:

- Six topic folders separate recursion fundamentals, subsequences/subsets, combinations/permutations, string generation/partitioning, constraint backtracking, and divide-and-conquer/stack problems.
- Filenames use stable, readable kebab-case paths; the malformed encoded apostrophe in one filename was normalized.
- Each problem has front matter for topic, tags, C++ language, review status, and code-validation status.
- Each problem has a learning card, active-recall prompts, and a 0/1/3/7/14/30-day revision tracker.
- The root index is grouped by topic; `PATTERN_MAP.md` enables pattern-first lookup.
- A reusable problem template, contribution rules, revision guide, local link/fence/metadata checker, and GitHub Actions check were added.

## Important preservation boundary

The original problem statements, solution text, sample cases, and embedded references were retained in each note under **Original solution notes**. The reorganization did not silently rewrite algorithms or claim that the supplied code is correct.

Every existing snippet is marked `code_status: not-compiled` and every note is marked `review_status: not-reviewed`. These statuses are deliberate: the repository checker validates organization and Markdown integrity, not C++ compilation or algorithmic correctness.

## Recommended next quality pass

1. **Validate each solution.** Identify its target platform/signature, compile or submit it, and record tested examples and edge cases.
2. **Audit complexity.** Re-derive time, auxiliary-space, and output-space bounds, especially for algorithms that enumerate many answers.
3. **Add source metadata.** Record the problem platform and canonical problem URL where known; add difficulty only when verified.
4. **Improve explanations.** Fill the recursive contract, state, base case, transition, invariant, dry run, and common mistakes in each learning card/template.
5. **Add executable tests selectively.** Once a snippet has a stable interface, consider a matching `.cpp` implementation and small test harness. Avoid maintaining two unsynchronized copies of the same code.

## Routine maintenance

Run `python3 scripts/check_repo.py` before committing. When a code sample is actually compiled or tested, update its `code_status` in the note; when the explanation and implementation have been personally reviewed, update `review_status` and use the revision tracker honestly.
