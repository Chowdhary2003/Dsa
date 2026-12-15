---
title: "Longest Happy Prefix"
category: "pattern-matching"
difficulty: "Advanced"
pattern: "KMP prefix function"
language: "C++17"
---

# Longest Happy Prefix

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

A string is called a happy prefix if is a non-empty prefix which is also a suffix (excluding itself).

Given a string s, return the longest happy prefix of s. Return an empty string "" if no such prefix exists.

## Recognition cue

Return the longest non-empty proper prefix that is also a suffix.

## Core idea

Compute the prefix-function/LPS array; the final value gives the required length.

## Invariant to remember

The final prefix-function value is the longest border of the entire string.

## Complexity

O(n) time, O(n) extra space.

## Edge cases to rehearse

- Empty string
- one character
- all repeated characters
- no border.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/longest-happy-prefix.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "level"
Output: "l"
Explanation: s contains 4 prefix excluding itself ("l", "le", "lev", "leve"), and suffix ("l", "el", "vel", "evel"). The largest prefix which is also suffix is given by "l".
```

```
Input: s = "ababab"
Output: "abab"
Explanation: "abab" is the largest prefix which is also suffix. They can overlap in the original string.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Longest%20Happy%20Prefix.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
