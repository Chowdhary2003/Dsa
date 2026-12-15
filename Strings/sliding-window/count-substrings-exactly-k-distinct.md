---
title: "Count substrings with exactly k distinct characters"
category: "sliding-window"
difficulty: "Intermediate"
pattern: "At-most K sliding window"
language: "C++17"
---

# Count substrings with exactly k distinct characters

Part of **Sliding Window & Substring Counting**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Count contiguous substrings with exactly k distinct lowercase letters.

## Recognition cue

Count contiguous substrings with exactly k distinct lowercase letters.

## Core idea

Use exactlyK(k) = atMostK(k) - atMostK(k-1). Each right endpoint contributes the number of valid starts.

## Invariant to remember

The window is the longest suffix ending at right with at most k distinct characters; all shorter suffixes are also valid.

## Complexity

O(n) time, O(26) extra space for lowercase English letters.

## Edge cases to rehearse

- k <= 0
- k larger than alphabet size
- repeated characters
- empty string.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/sliding-window/count-substrings-exactly-k-distinct.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Count%20substrings%20with%20exactly%20k%20distinct%20characters.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
