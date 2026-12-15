---
title: "Find All Anagrams in a String"
category: "sliding-window"
difficulty: "Intermediate"
pattern: "Fixed-size frequency window"
language: "C++17"
---

# Find All Anagrams in a String

Part of **Sliding Window & Substring Counting**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings s and p, return an array of all the start indices of p's anagrams in s. You may return the answer in any order.

## Recognition cue

Find all start indices where a fixed-size window is an anagram of the pattern.

## Core idea

Maintain character counts for the pattern and a window of equal length; compare the fixed-size frequency arrays as the window slides.

## Invariant to remember

The window always contains exactly |p| characters when it is checked.

## Complexity

O(n + 26) time, O(26) extra space for lowercase English letters, plus output.

## Edge cases to rehearse

- Pattern longer than text
- empty pattern convention
- repeated letters
- first and last windows.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/sliding-window/find-all-anagrams.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "cbaebabacd", p = "abc"
Output: [0,6]
Explanation:
The substring with start index = 0 is "cba", which is an anagram of "abc".
The substring with start index = 6 is "bac", which is an anagram of "abc".
```

```
Input: s = "abab", p = "ab"
Output: [0,1,2]
Explanation:
The substring with start index = 0 is "ab", which is an anagram of "ab".
The substring with start index = 1 is "ba", which is an anagram of "ab".
The substring with start index = 2 is "ab", which is an anagram of "ab".
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Find%20All%20Anagrams%20in%20a%20String.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
