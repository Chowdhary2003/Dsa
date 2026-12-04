# Changelog

## Greedy repository refresh

- Grouped the 18 source notes into six core pattern folders and one related-not-greedy folder.
- Preserved original problem statements and supplied examples where present.
- Added a master problem index, quick-reference table, study roadmap, pattern selector, greedy proof framework, and spaced-revision workflow.
- Standardized problem notes around recognition cues, correctness, complexity, assumptions, edge cases, and active recall.
- Corrected source-level issues in empty-input handling, missing C++ headers/namespace qualifiers, interval endpoint handling, zero-weight fractional-knapsack items, and jump-game unreachable cases.
- Replaced the gas-station nested scan with the standard O(n) total-balance/current-tank method.
- Replaced backward slot scanning in job sequencing with a disjoint-set latest-free-slot structure.
- Clearly separated Coin Change (unbounded DP) and Next Permutation from the greedy core.
- Added a repository checker for Markdown links, note structure, and optional C++17 snippet syntax compilation.

## Validation caveat

The C++ snippets are syntax-checked independently by the repository tool. This does not replace exhaustive runtime testing or platform-specific judge validation. Notes whose original formal statement was missing are explicitly marked as inferred.
