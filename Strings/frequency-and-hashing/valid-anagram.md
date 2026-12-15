---
title: "Valid Anagram"
category: "frequency-and-hashing"
difficulty: "Foundational"
pattern: "Frequency balance"
language: "C++17"
---

# Valid Anagram

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings s and t, return true if t is an anagram of s, and false otherwise.

## Recognition cue

Check whether two strings contain exactly the same multiset of characters.

## Core idea

Increment counts for one string and decrement for the other; all counts must finish at zero.

## Invariant to remember

A zero frequency balance for every byte means both strings contain identical character multiplicities.

## Complexity

O(n) time, O(256) extra space for byte strings.

## Edge cases to rehearse

- Different lengths
- repeated characters
- case sensitivity
- arbitrary byte values.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/valid-anagram.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "anagram", t = "nagaram"
Output: true
```

```
Input: s = "rat", t = "car"
Output: false
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Valid%20Anagram.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
