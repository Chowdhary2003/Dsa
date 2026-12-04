---
title: "Repeated String Match"
category: "pattern-matching"
difficulty: "Intermediate"
pattern: "Periodic string search"
language: "C++17"
---

# Repeated String Match

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings a and b, return the minimum number of times you should repeat string a so that string b is a substring of it. If it is impossible for b​​​​​​ to be a substring of a after repeating it, return -1.

Notice: string "abc" repeated 0 times is "", repeated 1 time is "abc" and repeated 2 times is "abcabc".

## Recognition cue

Find the minimum number of repetitions of a string a needed for b to appear as a substring.

## Core idea

Repeat a until its length reaches b, then check that string and one additional repetition.

## Invariant to remember

A match can begin near the end of the first sufficient repetition and cross at most one further boundary.

## Complexity

O(|a| + |b|) construction space; search cost depends on the substring-search implementation.

## Edge cases to rehearse

- Empty a
- empty b
- b already present
- match crosses repetition boundary
- impossible match.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/repeated-string-match.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: a = "abcd", b = "cdabcdab"
Output: 3
Explanation: We return 3 because by repeating a three times "abcdabcdabcd", b is a substring of it.
```

```
Input: a = "a", b = "aa"
Output: 2
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Repeated%20String%20Match.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
