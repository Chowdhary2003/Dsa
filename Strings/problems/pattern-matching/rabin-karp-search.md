---
title: "Rabin–Karp"
category: "pattern-matching"
difficulty: "Advanced"
pattern: "Rolling hash"
language: "C++17"
---

# Rabin–Karp

Part of **Pattern Matching**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Find all occurrences of a pattern by comparing rolling hashes and verifying candidate matches.

## Recognition cue

Find all occurrences of a pattern by comparing rolling hashes and verifying candidate matches.

## Core idea

Update the hash in constant time as the window moves; verify actual characters whenever hashes match.

## Invariant to remember

The rolling hash represents the current length-m window; verification prevents hash collisions from becoming false matches.

## Complexity

Expected O(n + m) time with a well-behaved hash; worst-case O(n·m) due to verification; O(1) extra space plus output.

## Edge cases to rehearse

- Pattern longer than text
- empty pattern convention
- overlapping matches
- deliberate hash collisions.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/pattern-matching/rabin-karp-search.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Rabin%20karp.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
