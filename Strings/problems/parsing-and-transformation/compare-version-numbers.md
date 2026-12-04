---
title: "Compare Version Numbers"
category: "parsing-and-transformation"
difficulty: "Intermediate"
pattern: "Token parsing + normalized comparison"
language: "C++17"
---

# Compare Version Numbers

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given two version strings, version1 and version2, compare them. A version string consists of revisions separated by dots '.'. The value of the revision is its integer conversion ignoring leading zeros.

To compare version strings, compare their revision values in left-to-right order. If one of the version strings has fewer revisions, treat the missing revision values as 0.

Return the following:
- If version1 < version2, return -1.
- If version1 > version2, return 1.
- Otherwise, return 0.

## Recognition cue

Compare dotted version strings by numeric revision values, ignoring leading zeroes.

## Core idea

Parse one revision at a time and compare normalized digit sequences by length then lexicographically; do not convert huge revisions to integers.

## Invariant to remember

At each iteration, all earlier revisions have been proven equal.

## Complexity

O(n + m) time, O(1) extra space.

## Edge cases to rehearse

- Leading zeroes
- missing trailing revisions
- very long revision
- multiple dots only if valid input permits them.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/compare-version-numbers.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: version1 = "1.2", version2 = "1.10"

Output: -1

Explanation:
version1's second revision is "2" and version2's second revision is "10": 2 < 10, so version1 < version2.
```

```
Input: version1 = "1.01", version2 = "1.001"

Output: 0

Explanation:
Ignoring leading zeroes, both "01" and "001" represent the same integer "1".
```

```
Input: version1 = "1.0", version2 = "1.0.0.0"

Output: 0

Explanation:
version1 has less revisions, which means every missing revision are treated as "0".
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Compare%20Version%20Numbers.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
