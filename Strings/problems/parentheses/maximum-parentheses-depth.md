---
title: "Maximum Nesting Depth of Parentheses"
category: "parentheses"
difficulty: "Foundational"
pattern: "Balance counter"
language: "C++17"
---

# Maximum Nesting Depth of Parentheses

Part of **Parentheses & Balance**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Find the maximum number of simultaneously open parentheses in a valid parentheses string.

## Recognition cue

Find the maximum number of simultaneously open parentheses in a valid parentheses string.

## Core idea

Increment on '(' and decrement on ')'; record the maximum balance after each opening.

## Invariant to remember

The running balance equals the number of unmatched opening parentheses in the processed prefix.

## Complexity

O(n) time, O(1) extra space.

## Edge cases to rehearse

- Empty string
- no parentheses
- nested pairs
- sequential primitive groups
- valid-input assumption.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parentheses/maximum-parentheses-depth.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Maximum%20Nesting%20Depth%20of%20the%20Parentheses.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
