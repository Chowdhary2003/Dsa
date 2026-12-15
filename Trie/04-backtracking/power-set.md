# Power Set

**Pattern:** Backtracking · include/exclude choices · recursion tree  
**Difficulty:** Fundamentals  
**Solution:** [`power_set.hpp`](../../solutions/backtracking/power_set.hpp)

## Problem

Generate every subset of an input array, including the empty subset.

## Core idea

At each recursion level, choose the next index to consider. Append one element, recurse from the following index, then remove the element to restore the previous state.

The current subset is recorded at the start of every recursive call, so every choice path contributes exactly one subset.

## Invariant

On entry to `generate(index, current)`, `current` contains only elements selected from indices strictly before `index`, in original array order. When the function returns, `current` is restored to its entry state.

## Example

Input: `[1, 2]`

Output (one valid order): `[[], [1], [1, 2], [2]]`.

For an empty input, the result is `[[]]`: there is exactly one subset, the empty subset.

## Complexity

For `n` input positions:

- Number of subsets: `2^n`.
- Time: `O(n × 2^n)` including the cost of copying each subset into the result.
- Auxiliary recursion/current-subset space: `O(n)`, excluding output.
- Output storage: `O(n × 2^n)`.

## Duplicate values

This implementation treats positions as distinct choices. Therefore input `[1, 1]` produces four index-based subsets: `[]`, `[1]`, `[1, 1]`, and another `[1]`. If the task asks for unique value-subsets, sort the input and skip equal values at the same recursion depth; that is a different variant.

## Pitfalls to remember

- Always backtrack with `pop_back()` after the recursive call.
- Start the recursive call at `i + 1` to avoid reusing an index.
- Record the empty subset.
- Do not claim `O(2^n)` time when copying all subsets; the output itself contains `O(n × 2^n)` elements.

## Active-recall prompts

1. Why is recursion called with `i + 1`?
2. What breaks if `pop_back()` is removed?
3. Why does an empty input still have one subset?
4. How would you avoid duplicate value-subsets?
