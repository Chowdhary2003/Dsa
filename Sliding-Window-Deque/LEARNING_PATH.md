# Learning Path

Follow the sequence below to learn the ideas incrementally rather than solving problems in arbitrary order.

## Stage 1 — Fixed-size windows

1. [Count distinct values in each k-window](./01-fixed-window/Count%20Distinct%20Element%20in%20Every%20K%20Size%20Window.md)
2. [Search for anagram substring](./01-fixed-window/Search%20for%20Anagram%20Substring.md)
3. [Maximum points from cards](./01-fixed-window/Maximum%20Points%20You%20Can%20Obtain%20from%20Cards.md)

**Mastery check:** Explain the entering and leaving elements without looking at code. Explain why a complement window works for the card problem.

## Stage 2 — Variable-size windows

1. [Longest substring without repeating characters](./02-variable-window/Longest%20Substring%20Without%20Repeating%20Characters.md)
2. [Max Consecutive Ones III](./02-variable-window/Max%20Consecutive%20Ones%20III.md)
3. [Longest Repeating Character Replacement](./02-variable-window/Longest%20Repeating%20Character%20Replacement.md)
4. [Minimum Window Substring](./02-variable-window/Minimum%20Window%20Substring.md)
5. [Number of Substrings Containing All Three Characters](./02-variable-window/Number%20of%20Substrings%20Containing%20All%20Three%20Characters.md)
6. [Smallest Subarray With K Distinct Elements](./02-variable-window/Smallest%20Subarray%20With%20K%20Distinct%20Elements.md)

**Mastery check:** State the window invariant and whether to shrink while invalid or while valid. Distinguish longest from shortest objectives.

## Stage 3 — Count subarrays

1. [Binary Subarrays With Sum](./03-counting-subarrays/Binary%20Subarrays%20With%20Sum.md)
2. [Count Number of Nice Subarrays](./03-counting-subarrays/Count%20Number%20of%20Nice%20Subarrays.md)
3. [Subarrays with K Different Integers](./03-counting-subarrays/Subarrays%20with%20K%20Different%20Integers.md)

**Mastery check:** Derive the prefix-state lookup and explain `atMost(k) - atMost(k-1)` from first principles.

## Stage 4 — Monotonic deque

1. [Sliding Maximum](./04-monotonic-deque/Sliding%20Maximum.md)
2. [Maximum in Subarrays of length K](./04-monotonic-deque/Maximum%20in%20Subarrays%20of%20length%20K.md)

**Mastery check:** Explain why each index is pushed once and popped at most once, and why the front is always the maximum.

## Stage 5 — Deque as a data structure

1. [Implement Deque](./05-deque-data-structure/Implement%20Deque.md)

**Mastery check:** Trace front/rear after wraparound, filling, popping to empty, and reusing the buffer.

## Completion standard

A problem is mastered when you can, without notes:

- identify the pattern from the problem statement;
- state the invariant precisely;
- derive the transition and termination conditions;
- explain time and auxiliary space complexity;
- implement and test a solution including boundary cases.
