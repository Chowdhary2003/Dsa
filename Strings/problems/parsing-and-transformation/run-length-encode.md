---
title: "Encode the Message (Run-Length Encoding)"
category: "parsing-and-transformation"
difficulty: "Foundational"
pattern: "Run-length encoding"
language: "C++17"
---

# Encode the Message (Run-Length Encoding)

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

You have been given a text message. You have to return the Run-length Encoding of the given message.

Run-length encoding is a fast and simple method of encoding strings. The basic idea is to represent repeated successive characters as the character and a single count. For example, the string "aaaabbbccdaa" would be encoded as "a4b3c2d1a2".

## Recognition cue

Encode consecutive equal characters as a character followed by its run length.

## Core idea

Walk through the string once, closing a run whenever the next character differs or the input ends.

## Invariant to remember

The current run count always equals the number of consecutive copies of the current character seen since the last boundary.

## Complexity

O(n) time, O(n) output space.

## Edge cases to rehearse

- Empty input
- one character
- all same
- alternating characters
- count greater than 9.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/run-length-encode.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Sample Input 1 :
aabbc
abcd
abbdcaas
Sample Output 1 :
a2b2c1
a1b1c1d1
a1b2d1c1a2s1
Explaination for Sample Input 1:
Test Case 1: As 2 consecutive 'a', 2 consecutive 'b', and 1 'c' are present in the given string so output is "a2b2c1".

Test Case 2: As 1 consecutive 'a', 1 consecutive 'b', 1 consecutive 'c' and 1 consecutive 'd' are present in the given string so output is "a1b1c1d1".

Test Case 3: As 1 consecutive 'a', 2 consecutive 'b', 1 consecutive 'd', 1consecutive 'c', 2 consecutive 'a' and 1 consecutive 's' are present in the given string so output is "a1b2d1c1a2s1".
```

```
Sample Input 2:
sadasd
adsad
Sample Output 2:
s1a1d1a1s1d1
a1d1s1a1d1
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Encode%20the%20Message.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
