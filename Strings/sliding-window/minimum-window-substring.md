---
title: "Minimum Window Substring"
category: "sliding-window"
difficulty: "Advanced"
pattern: "Variable-size frequency window"
language: "C++17"
---

# Minimum Window Substring

Part of **Sliding Window & Substring Counting**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings s and t of lengths m and n respectively, return the minimum window substring of s such that every character in t (including duplicates) is included in the window. If there is no such substring, return the empty string "".

The testcases will be generated such that the answer is unique.

## Recognition cue

Find the shortest substring of s containing all characters of t with multiplicity.

## Core idea

Expand right until all required character counts are satisfied, then shrink left while preserving validity.

## Invariant to remember

formed counts how many distinct required characters meet their required multiplicity; the window is valid when formed equals required.

## Complexity

O(n + m) expected time, O(Σ) extra space with hash maps.

## Edge cases to rehearse

- t empty
- no solution
- duplicate target characters
- equal-length multiple windows.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/sliding-window/minimum-window-substring.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"
Explanation: The minimum window substring "BANC" includes 'A', 'B', and 'C' from string t.
```

```
Input: s = "a", t = "a"
Output: "a"
Explanation: The entire string s is the minimum window.
```

```
Input: s = "a", t = "aa"
Output: ""
Explanation: Both 'a's from t must be included in the window.
Since the largest window of s only has one 'a', return empty string.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Minimum%20Window%20Substring.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
