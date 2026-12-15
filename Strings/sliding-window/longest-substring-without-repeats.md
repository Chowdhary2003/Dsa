---
title: "Longest Substring Without Repeating Characters"
category: "sliding-window"
difficulty: "Intermediate"
pattern: "Variable-size window + last-seen index"
language: "C++17"
---

# Longest Substring Without Repeating Characters

Part of **Sliding Window & Substring Counting**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given a string s, find the length of the longest substring without duplicate characters.

## Recognition cue

Find the length of the longest substring containing no repeated characters.

## Core idea

Store each character's last index; when it repeats inside the current window, jump left just past its previous occurrence.

## Invariant to remember

The current window [left, right] contains no duplicates after each iteration.

## Complexity

O(n) expected time, O(min(n, Σ)) extra space.

## Edge cases to rehearse

- Empty string
- all same character
- repeated character before left
- alternating characters.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/sliding-window/longest-substring-without-repeats.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3.
```

```
Input: s = "bbbbb"
Output: 1
Explanation: The answer is "b", with the length of 1.
```

```
Input: s = "pwwkew"
Output: 3
Explanation: The answer is "wke", with the length of 3.
Notice that the answer must be a substring, "pwke" is a subsequence and not a substring.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Longest%20Substring%20Without%20Repeating%20Characters.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
