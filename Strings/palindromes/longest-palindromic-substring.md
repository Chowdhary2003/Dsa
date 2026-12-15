---
title: "Longest Palindromic Substring"
category: "palindromes"
difficulty: "Intermediate"
pattern: "Expand around centre"
language: "C++17"
---

# Longest Palindromic Substring

Part of **Palindrome Problems**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given a string s, return the longest palindromic substring in s.

## Recognition cue

Return the longest contiguous substring that is a palindrome.

## Core idea

Treat each index and each gap between adjacent indices as a centre; expand while the two sides match.

## Invariant to remember

Every palindrome has either one centre character or one centre gap.

## Complexity

O(n²) time, O(1) extra space.

## Edge cases to rehearse

- Empty/single-character input
- even and odd palindromes
- ties
- repeated characters.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/palindromes/longest-palindromic-substring.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "babad"
Output: "bab"
Explanation: "aba" is also a valid answer.
```

```
Input: s = "cbbd"
Output: "bb"
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Longest%20Palindromic%20Substring.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
