---
title: "Valid Palindrome"
category: "two-pointers"
difficulty: "Foundational"
pattern: "Two pointers + character filtering"
language: "C++17"
---

# Valid Palindrome

Part of **Two Pointers**. Difficulty is a study estimate, not an external platform rating.

## Problem

A phrase is a palindrome if, after converting all uppercase letters into lowercase letters and removing all non-alphanumeric characters, it reads the same forward and backward. Alphanumeric characters include letters and numbers.

Given a string s, return true if it is a palindrome, or false otherwise.

## Recognition cue

Check whether a string is a palindrome after ignoring non-alphanumeric bytes and case.

## Core idea

Move inward from both ends, skipping non-alphanumeric bytes and comparing lowercased remaining characters.

## Invariant to remember

All previously compared pairs are equal after normalization.

## Complexity

O(n) time, O(1) extra space.

## Edge cases to rehearse

- Empty/all-punctuation input
- mixed case
- digits
- unsigned-char safety for ctype calls.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/two-pointers/valid-palindrome.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "A man, a plan, a canal: Panama"
Output: true
Explanation: "amanaplanacanalpanama" is a palindrome.
```

```
Input: s = "race a car"
Output: false
Explanation: "raceacar" is not a palindrome.
```

```
Input: s = " "
Output: true
Explanation: s is an empty string "" after removing non-alphanumeric characters.
Since an empty string reads the same forward and backward, it is a palindrome.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Valid%20Palindrome.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
