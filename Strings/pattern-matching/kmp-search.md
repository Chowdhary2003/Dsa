---
title: "KMP algorithm"
category: "pattern-matching"
difficulty: "Advanced"
pattern: "KMP / prefix function"
language: "C++17"
---

# KMP algorithm

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Determine whether a pattern occurs in a text without rechecking text characters.

## Recognition cue

Determine whether a pattern occurs in a text without rechecking text characters.

## Core idea

Build the LPS array, then use it to fall back within the pattern after mismatches.

## Invariant to remember

lps[j-1] is the length of the longest proper prefix that is also a suffix of the matched pattern prefix.

## Complexity

O(n + m) time, O(m) extra space.

## Edge cases to rehearse

- Empty pattern
- pattern longer than text
- overlapping matches
- repeated-prefix patterns.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/kmp-search.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/KMP%20algorithm.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
