---
title: "Isomorphic Strings"
category: "frequency-and-hashing"
difficulty: "Intermediate"
pattern: "Bijective character mapping"
language: "C++17"
---

# Isomorphic Strings

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two strings s and t, determine if they are isomorphic.

Two strings s and t are isomorphic if the characters in s can be replaced to get t.

All occurrences of a character must be replaced with another character while preserving the order of characters. No two characters may map to the same character, but a character may map to itself.

## Recognition cue

Check whether two equal-length strings admit a one-to-one character mapping.

## Core idea

Maintain mappings in both directions; reject any conflicting forward or reverse mapping.

## Invariant to remember

A valid mapping is consistent in both directions for every processed position.

## Complexity

O(n) expected time, O(Σ) space for the distinct byte alphabet.

## Edge cases to rehearse

- Different lengths
- repeated source character maps inconsistently
- two source characters map to one target.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/isomorphic-strings.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "egg", t = "add"

Output: true

Explanation:
The strings s and t can be made identical by:
Mapping 'e' to 'a'.
Mapping 'g' to 'd'.
```

```
Input: s = "foo", t = "bar"

Output: false

Explanation:
The strings s and t can not be made identical as 'o' needs to be mapped to both 'a' and 'r'.
```

```
Input: s = "paper", t = "title"

Output: true
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Isomorphic%20Strings%20or%20not.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
