---
title: "Sum of Beauty of All Substrings"
category: "sliding-window"
difficulty: "Intermediate"
pattern: "Enumerate starts + incremental frequencies"
language: "C++17"
---

# Sum of Beauty of All Substrings

Part of **Sliding Window & Substring Counting**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given a string s, return the sum of beauty of all of its substrings.

The beauty of a string is the difference in frequencies between the most frequent and least frequent characters.

## Recognition cue

Sum max-frequency minus min-positive-frequency over every substring.

## Core idea

Fix a start index, extend the end one position at a time, update counts, and measure the max/min over present characters.

## Invariant to remember

The frequency structure represents exactly the current substring; absent characters are excluded from the minimum.

## Complexity

O(n²·Σ) time, O(Σ) extra space for a fixed alphabet.

## Edge cases to rehearse

- Single-character substrings have beauty 0
- repeated characters
- multiple distinct characters
- large sum type.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/sliding-window/sum-of-substring-beauty.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "aabcb"
Output: 5
Explanation: The substrings with non-zero beauty are ["aab","aabc","aabcb","abcb","bcb"], each with beauty equal to 1.
```
```
Input: s = "aabcbaa"
Output: 17
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Sum%20of%20beauty%20of%20all%20substring.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
