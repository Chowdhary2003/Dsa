# Sliding Window & Deque — Problem-Solving Repository

A compact C++ knowledge base for **fixed windows, variable windows, frequency constraints, subarray counting, monotonic deques, and deque implementation**.

**15 problems · 5 pattern groups · C++ · Markdown-first**

## Start here

1. Read [the pattern map](./PATTERN_MAP.md) before opening individual problems.
2. Follow the [learning path](./LEARNING_PATH.md) for a deliberate progression.
3. Use each problem's **invariant**, **worked example**, and **active-recall prompts** before looking at the code.
4. Record confidence and dates in the [revision tracker](./REVISION_TRACKER.md).
5. Use the [problem template](./PROBLEM_TEMPLATE.md) for every new note.

## Problem index

### Fixed Window

- [Count Distinct Element in Every K Size Window](./01-fixed-window/Count%20Distinct%20Element%20in%20Every%20K%20Size%20Window.md)
- [Maximum Points You Can Obtain from Cards](./01-fixed-window/Maximum%20Points%20You%20Can%20Obtain%20from%20Cards.md)
- [Search for Anagram Substring](./01-fixed-window/Search%20for%20Anagram%20Substring.md)

### Variable Window

- [Longest Substring Without Repeating Characters](./02-variable-window/Longest%20Substring%20Without%20Repeating%20Characters.md)
- [Longest Repeating Character Replacement](./02-variable-window/Longest%20Repeating%20Character%20Replacement.md)
- [Max Consecutive Ones III](./02-variable-window/Max%20Consecutive%20Ones%20III.md)
- [Minimum Window Substring](./02-variable-window/Minimum%20Window%20Substring.md)
- [Number of Substrings Containing All Three Characters](./02-variable-window/Number%20of%20Substrings%20Containing%20All%20Three%20Characters.md)
- [Smallest Subarray With K Distinct Elements](./02-variable-window/Smallest%20Subarray%20With%20K%20Distinct%20Elements.md)

### Counting Subarrays

- [Binary Subarrays With Sum](./03-counting-subarrays/Binary%20Subarrays%20With%20Sum.md)
- [Count Number of Nice Subarrays](./03-counting-subarrays/Count%20Number%20of%20Nice%20Subarrays.md)
- [Subarrays with K Different Integers](./03-counting-subarrays/Subarrays%20with%20K%20Different%20Integers.md)

### Monotonic Deque

- [Sliding Maximum](./04-monotonic-deque/Sliding%20Maximum.md)
- [Maximum in Subarrays of length K](./04-monotonic-deque/Maximum%20in%20Subarrays%20of%20length%20K.md)

### Deque Data Structure

- [Implement Deque](./05-deque-data-structure/Implement%20Deque.md)

## Repository tools and conventions

- [Pattern map](./PATTERN_MAP.md) — choose a technique from the problem's constraints.
- [Learning path](./LEARNING_PATH.md) — suggested order and mastery checkpoints.
- [Revision workflow](./REVISION_WORKFLOW.md) — spaced repetition and session format.
- [Revision tracker](./REVISION_TRACKER.md) — a lightweight progress board.
- [Problem template](./PROBLEM_TEMPLATE.md) — consistent note structure.
- [Contributing guide](./CONTRIBUTING.md) — rules for adding or editing solutions.
- [Upgrade notes](./UPGRADE_NOTES.md) — what changed and what still needs verification.

## Design principles

- **Code is the reference implementation, not the explanation.** Learn the invariant first.
- **One problem, one canonical note.** Related duplicates are cross-linked rather than silently merged.
- **State assumptions explicitly.** Alphabet, input bounds, indexing, and invalid-input behavior belong in the note.
- **Prefer active recall.** Reconstruct the approach before rereading the implementation.
- **Keep the workflow low-friction.** Plain Markdown works in GitHub, VS Code, and Obsidian.

## Validation

Run `python tools/check_repository.py` and `python tools/check_cpp_snippets.py` from the repository root. The first checks the index, required note sections, relative Markdown links, and fenced-code balance. The second syntax-checks every C++ snippet in C++17 mode. Neither proves algorithmic correctness against all problem constraints.
