---
title: "Find the First Occurrence in a String"
category: "pattern-matching"
difficulty: "Advanced"
pattern: "KMP / prefix function"
language: "C++17"
---

# Find the First Occurrence in a String

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings needle and haystack, return the index of the first occurrence of needle in haystack, or -1 if needle is not part of haystack.

## Recognition cue

Return the first starting index of a pattern in a text, or -1 if absent.

## Core idea

Build LPS for the pattern and use KMP to scan the text in linear time.

## Invariant to remember

The KMP state j is the longest prefix of the pattern matching a suffix of the text processed so far.

## Complexity

O(n + m) time, O(m) extra space.

## Edge cases to rehearse

- Empty pattern
- pattern longer than text
- no match
- overlapping prefix/suffix.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/first-occurrence-kmp.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: haystack = "sadbutsad", needle = "sad"
Output: 0
Explanation: "sad" occurs at index 0 and 6.
The first occurrence is at index 0, so we return 0.
```

```
Input: haystack = "leetcode", needle = "leeto"
Output: -1
Explanation: "leeto" did not occur in "leetcode", so we return -1.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Find%20the%20Index%20of%20the%20First%20Occurrence%20in%20a%20String.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
