---
title: "First Non-Repeating Character"
category: "frequency-and-hashing"
difficulty: "Foundational"
pattern: "Frequency counting"
language: "C++17"
---

# First Non-Repeating Character

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

Ninja is now bored with numbers and is now playing with characters but hates when he gets repeated characters. Ninja is provided a string, and he wants to return the first unique character in the string.The string will contain characters only from the English alphabet set, i.e., ('A' - 'Z') and ('a' - 'z'). If there is no non-repeating character, print the first character of the string. If there is no non-repeating character, return the first character of the string.

## Recognition cue

Find the first character that occurs once; this note returns the first input character as a fallback if no unique character exists.

## Core idea

Count all characters, then scan in original order for the first count equal to one.

## Invariant to remember

The second pass preserves the order required by the phrase “first unique”.

## Complexity

O(n) expected time, O(Σ) extra space.

## Edge cases to rehearse

- Empty input
- no unique character
- all characters unique.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/first-non-repeating-character.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Sample Input 1 :
aDcadhc
AabBcC
Sample Output 1:
 D
 A
Explanation for Sample Input 1:
In the first test case, ‘a’ is repeated.’ D’ is the first non-repeating character in the string, so we return it.

In the second test case, all the characters are non-repeating, so we return the first character.
```

```
Sample Input 2 :
 ABcd
 AAAbcdb
Sample Output 2:
 A
 c 
```

## Relationship to the adjacent note

This is a near-duplicate of [First Unique Character](./first-unique-character.md). Both use the same count-then-scan pattern and preserve the original note's “return the first input character if none is unique” fallback. Keep both if you are collecting source-platform variants; otherwise, revise one as the canonical exercise and use the other for spaced recall.

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/First%20non%20repeating%20character.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
