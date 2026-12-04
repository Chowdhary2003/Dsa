---
title: "Add Binary"
category: "parsing-and-transformation"
difficulty: "Foundational"
pattern: "Digit arithmetic + carry"
language: "C++17"
---

# Add Binary

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two binary strings a and b, return their sum as a binary string.

## Recognition cue

Add two non-negative binary strings without converting them to machine integers.

## Core idea

Process from right to left, add corresponding bits plus carry, append sum modulo 2, and propagate sum divided by 2.

## Invariant to remember

At each step, carry is the overflow into the next more significant bit.

## Complexity

O(n + m) time, O(n + m) output space.

## Edge cases to rehearse

- Different lengths
- final carry
- leading zeroes
- empty inputs if allowed.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/add-binary.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: a = "11", b = "1"
Output: "100"
```

```
Input: a = "1010", b = "1011"
Output: "10101"
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Add%20Binary.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
