# Changelog

## Strings repository refresh

- Reorganized 40 problems into 9 pattern-oriented categories.
- Added structured study notes: recognition cue, core idea, invariant, complexity, edge cases, and recall prompts.
- Separated maintained C++17 sources from learning notes.
- Preserved all original Markdown files under `source-notes/`.
- Added staged learning path, pattern cheat sheet, spaced-revision workflow, and progress tracking in Markdown and CSV.
- Added a reusable note template and contribution rules.
- Corrected several concrete source issues:
  - Next-palindrome helper had a non-boolean `isPalindrome` implementation; it is now a proper predicate and the carry/mirroring logic is explicit.
  - Exact-K distinct substring helper now handles `k <= 0` and avoids copying the input string.
  - Empty inputs and empty patterns are handled in relevant prefix/search/window routines.
  - KMP and Z search no longer depend on a delimiter byte that could also occur in the input.
  - Rabin–Karp guards `m > n` and uses a rolling hash plus exact verification.
  - Version comparison no longer risks integer overflow on very long revisions.
  - `atoi` uses a sign-aware overflow limit, including the asymmetric `INT_MIN` magnitude.
  - Longest-substring code uses C++17-compatible lookup rather than `unordered_map::contains`.
  - Roman numeral conversion now includes the missing integer-to-Roman direction.
  - TimeMap's unused comparator was removed and the timestamp-ordering contract is documented.
- Added repository-wide C++17 syntax checks and 16 focused runtime smoke-test groups.
