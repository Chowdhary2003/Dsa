---
title: "Z algorithm"
category: "pattern-matching"
difficulty: "Advanced"
pattern: "Z-function / Z-box"
language: "C++17"
---

# Z algorithm

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Compute the Z array and use it to count pattern occurrences in a text.

## Recognition cue

Compute the Z array and use it to count pattern occurrences in a text.

## Core idea

Reuse values inside the current [left, right] Z-box, then extend matching characters beyond its right boundary.

## Invariant to remember

For each i, z[i] is the longest prefix of the whole sequence matching the suffix starting at i.

## Complexity

O(n + m) time, O(n + m) extra space for pattern search.

## Edge cases to rehearse

- Empty pattern convention
- separator collision
- overlapping matches
- text contains sentinel-like bytes.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/z-algorithm.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Z%20algorithm.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
