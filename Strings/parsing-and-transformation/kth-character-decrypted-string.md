---
title: "K-th Character of Decrypted String"
category: "parsing-and-transformation"
difficulty: "Advanced"
pattern: "Run-length encoded block scan"
language: "C++17"
---

# K-th Character of Decrypted String

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Find the 1-indexed k-th character in an encoded string made of letter blocks followed by repeat counts.

## Recognition cue

Find the 1-indexed k-th character in an encoded string made of letter blocks followed by repeat counts.

## Core idea

Scan each letter block and its repeat count; subtract whole expanded block lengths until k falls inside one block.

## Invariant to remember

The remaining k is always relative to the unprocessed suffix of the expanded string.

## Complexity

O(n) time in encoded input length, O(1) extra space.

## Edge cases to rehearse

- k <= 0
- missing count
- huge count
- k beyond total expanded length
- multi-digit repeat count.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/kth-character-decrypted-string.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Find%20K%E2%80%99th%20Character%20of%20Decrypted%20String.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
