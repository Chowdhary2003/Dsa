---
title: "First Unique Character"
category: "frequency-and-hashing"
difficulty: "Foundational"
pattern: "Frequency counting"
language: "C++17"
---

# First Unique Character

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

Ninja is provided a string, and he wants to return the first unique character in the string.

The string will contain characters only from the English alphabet set, i.e., ('A' - 'Z') and ('a' - 'z').
If there is no non-repeating character, print the first character of the string

## Recognition cue

Return the first character that appears exactly once; the source note uses the first character as a fallback when none exists.

## Core idea

Count byte frequencies, then scan the original string from left to right.

## Invariant to remember

The second pass preserves original order, so the first frequency-one character is the required answer.

## Complexity

O(n) time, O(1) extra space for a fixed byte alphabet.

## Edge cases to rehearse

- Empty input
- no unique character
- uppercase and lowercase distinction.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/first-unique-character.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Sample Input :
aDcadhc
AabBcC

Sample Output :
 D
 A

Explanation for Sample Input :
In the first test case, ‘a’ is repeated.’ D’ is the first non-repeating character in the string, so we return it.

In the second test case, all the characters are non-repeating, so we return the first character.
```

## Relationship to the adjacent note

This is a near-duplicate of [First Non-Repeating Character](./first-non-repeating-character.md). Both use the same count-then-scan pattern and preserve the original note's fallback to the first input character when no unique character exists.

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/First%20unique%20character.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
