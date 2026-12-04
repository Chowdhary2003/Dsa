---
title: "Longest Palindrome"
category: "palindromes"
difficulty: "Foundational"
pattern: "Frequency parity"
language: "C++17"
---

# Longest Palindrome

Part of **Palindrome Problems**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given a string s which consists of lowercase or uppercase letters, return the length of the longest palindrome that can be built with those letters.

Letters are case sensitive, for example, "Aa" is not considered a palindrome.

## Recognition cue

Find the maximum palindrome length constructible by rearranging the input characters.

## Core idea

Use every pair of equal characters; at most one odd-frequency character can occupy the centre.

## Invariant to remember

All even pairs can be used, and a centre is possible exactly when at least one frequency is odd.

## Complexity

O(n) expected time, O(Σ) space.

## Edge cases to rehearse

- Empty string
- all frequencies even
- one or many odd frequencies
- case sensitivity.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/palindromes/longest-palindrome-from-characters.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "abccccdd"
Output: 7
Explanation: One longest palindrome that can be built is "dccaccd", whose length is 7.
```

```
Input: s = "a"
Output: 1
Explanation: The longest palindrome that can be built is "a", whose length is 1.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Longest%20Palindrome.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
