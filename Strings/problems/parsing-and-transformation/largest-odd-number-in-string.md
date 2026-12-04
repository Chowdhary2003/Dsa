---
title: "Largest Odd Number in a String"
category: "parsing-and-transformation"
difficulty: "Foundational"
pattern: "Greedy suffix scan"
language: "C++17"
---

# Largest Odd Number in a String

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

You are given a string num, representing a large integer. Return the largest-valued odd integer (as a string) that is a non-empty substring of num, or an empty string "" if no odd integer exists.

A substring is a contiguous sequence of characters within a string.

## Recognition cue

Return the largest-valued odd integer that is a non-empty prefix substring of a digit string.

## Core idea

Scan from right to left for the last odd digit; the answer is the prefix ending there.

## Invariant to remember

A decimal integer is odd exactly when its final digit is odd; moving the endpoint right increases the value.

## Complexity

O(n) time, O(1) extra space (excluding returned substring).

## Edge cases to rehearse

- No odd digit
- odd final digit
- leading zeroes
- empty string.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/largest-odd-number-in-string.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: num = "52"
Output: "5"
Explanation: The only non-empty substrings are "5", "2", and "52". "5" is the only odd number.
```
```
Input: num = "4206"
Output: ""
Explanation: There are no odd numbers in "4206".
```
```
Input: num = "35427"
Output: "35427"
Explanation: "35427" is already an odd number.

```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Largest%20odd%20number%20in%20string.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
