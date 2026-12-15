---
title: "Sort Characters By Frequency"
category: "frequency-and-hashing"
difficulty: "Intermediate"
pattern: "Frequency buckets"
language: "C++17"
---

# Sort Characters By Frequency

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

The original note did not include a formal problem statement. This study card describes the task implied by the stored implementation: Rearrange characters so that higher-frequency characters come first.

## Recognition cue

Rearrange characters so that higher-frequency characters come first.

## Core idea

Count each byte, group characters by frequency, then emit buckets from highest to lowest frequency.

## Invariant to remember

Every character is emitted exactly its frequency number of times; bucket index is that frequency.

## Complexity

O(n + Σ) time, O(n + Σ) extra space for a fixed byte alphabet.

## Edge cases to rehearse

- Empty input
- one distinct character
- all frequencies tied
- non-ASCII bytes.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/sort-characters-by-frequency.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

_No test-case section was present in the original note. Add at least one normal case, one boundary case, and one adversarial case during revision._

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Sort%20Characters%20By%20Frequency.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
