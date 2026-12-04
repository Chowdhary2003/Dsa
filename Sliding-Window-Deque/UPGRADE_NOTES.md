# Upgrade Notes

## What is improved

- **Navigation:** 15 notes are grouped into five problem-solving families rather than a flat alphabetical list.
- **Learning:** each note teaches recognition, the core idea, the invariant, and a worked example before showing the code.
- **Revision:** active-recall prompts, per-note revision logs, and a central spaced-repetition tracker turn saved code into a repeatable study process.
- **Consistency:** the problem template makes new notes predictable and searchable.
- **Maintenance:** a script checks the index, required sections, links, and Markdown fences.

## Important source-specific caveats

- Two maximum-in-window notes are intentionally retained because one returns a vector and the other prints results; they teach the same monotonic deque pattern.
- `Search for Anagram Substring` is still a 26-bucket uppercase A-Z implementation. It now rejects out-of-domain input safely; it is not a general Unicode anagram matcher.
- `Longest Repeating Character Replacement` uses a stale non-decreasing `maxFreq`, a known optimization for finding the maximum length. The note explains its scope.
- `Implement Deque` uses `-1` as the empty sentinel, so it cannot distinguish empty from a stored value of -1 through the accessor return alone.
- Several original problem statements were inferred from the function name and implementation; those inferences remain explicitly labelled in the source-derived text.

## What is not claimed

- The repository does not yet contain verified external problem links or authoritative difficulty ratings.
- The integrity checker does not compile every snippet against a specific judge signature.
- No performance benchmark has been run; the complexity entries are analytical, based on the implementation.

## Suggested next validation pass

1. Compile each C++ snippet in the target judge's required signature.
2. Add small executable tests for boundary cases and randomized differential checks for the window/deque algorithms.
3. Verify every inferred prompt against the original problem source before adding external links.
4. Promote a problem to `Mastered` only after it passes an independent, timed re-solve.
