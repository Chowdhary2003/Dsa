---
title: "Shortest Palindrome"
category: "palindromes"
difficulty: "Advanced"
pattern: "KMP prefix function"
language: "C++17"
---

# Shortest Palindrome

Part of **Palindrome Problems**. Difficulty is a study estimate, not an external platform rating.

## Problem

You are given a string s. You can convert s to a palindrome by adding characters in front of it.

Return the shortest palindrome you can find by performing this transformation.

## Recognition cue

Prepend the fewest characters to make the string a palindrome.

## Core idea

The longest palindromic prefix equals the longest prefix of s matching a suffix of reverse(s); use a prefix function with a unique separator.

## Invariant to remember

The final prefix-function value gives the longest palindromic prefix length.

## Complexity

O(n) time, O(n) extra space.

## Edge cases to rehearse

- Empty string
- already palindrome
- separator character appears in input
- no long palindromic prefix.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/palindromes/shortest-palindrome.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "aacecaaa"
Output: "aaacecaaa"
```

```
Input: s = "abcd"
Output: "dcbabcd"
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Shortest%20Palindrome.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
