---
title: "Ransom Note"
category: "frequency-and-hashing"
difficulty: "Foundational"
pattern: "Frequency decrement"
language: "C++17"
---

# Ransom Note

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings ransomNote and magazine, return true if ransomNote can be constructed by using the letters from magazine and false otherwise.

Each letter in magazine can only be used once in ransomNote.

## Recognition cue

Check whether the magazine contains enough copies of every character required by the ransom note.

## Core idea

Count available letters, then decrement for each required letter; fail as soon as a count goes negative.

## Invariant to remember

A non-negative count means the processed demand can still be supplied from the unused magazine characters.

## Complexity

O(n + m) time, O(1) extra space for lowercase English letters.

## Edge cases to rehearse

- Empty note
- insufficient repeated letters
- extra magazine characters
- lowercase-input assumption.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/ransom-note.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: ransomNote = "a", magazine = "b"
Output: false
```

```
Input: ransomNote = "aa", magazine = "ab"
Output: false
```

```
Input: ransomNote = "aa", magazine = "aab"
Output: true
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Ransom%20Note.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
