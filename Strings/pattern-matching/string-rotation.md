---
title: "Check Whether One String Is a Rotation of Another"
category: "pattern-matching"
difficulty: "Foundational"
pattern: "Circular string observation"
language: "C++17"
---

# Check Whether One String Is a Rotation of Another

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings s and goal, return true if and only if s can become goal after some number of shifts on s.

A shift on s consists of moving the leftmost character of s to the rightmost position.

## Recognition cue

Check whether goal can be obtained by repeatedly moving the first character of s to the end.

## Core idea

If lengths match, search for goal inside s+s.

## Invariant to remember

Every cyclic rotation of s is a length-|s| substring of s+s.

## Complexity

O(n) expected search time, O(n) extra space for concatenation.

## Edge cases to rehearse

- Empty strings
- unequal lengths
- identical strings
- repeated characters.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/string-rotation.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "abcde", goal = "cdeab"
Output: true
```
```
Input: s = "abcde", goal = "abced"
Output: false

```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/check%20if%20one%20string%20is%20rotation%20of%20another.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
