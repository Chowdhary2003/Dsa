---
title: "Count and Say"
category: "parsing-and-transformation"
difficulty: "Intermediate"
pattern: "Iterative run-length generation"
language: "C++17"
---

# Count and Say

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

The count-and-say sequence is a sequence of digit strings defined by the recursive formula:
- countAndSay(1) = "1"
- countAndSay(n) is the run-length encoding of countAndSay(n - 1).

Run-length encoding (RLE) is a string compression method that works by replacing consecutive identical characters (repeated 2 or more times) with the concatenation of the character and the number marking the count of the characters (length of the run). For example, to compress the string "3322251" we replace "33" with "23", replace "222" with "32", replace "5" with "15" and replace "1" with "11". Thus the compressed string becomes "23321511".

Given a positive integer n, return the nth element of the count-and-say sequence.

## Recognition cue

Generate the n-th term of the count-and-say sequence.

## Core idea

Start from "1" and repeatedly describe each maximal run in the previous term as count followed by digit.

## Invariant to remember

Each new term is derived entirely from the previous term; runs are processed left to right.

## Complexity

O(L) per generated term, where L is the previous term length; O(L') working space for the next term.

## Edge cases to rehearse

- n <= 0
- n = 1
- one long run
- multiple adjacent runs.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/count-and-say.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: n = 4
Output: "1211"

Explanation:
countAndSay(1) = "1"
countAndSay(2) = RLE of "1" = "11"
countAndSay(3) = RLE of "11" = "21"
countAndSay(4) = RLE of "21" = "1211"
```

```
Input: n = 1
Output: "1"

Explanation:
This is the base case.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Count%20and%20Say.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
