---
title: "Next Smallest Palindrome"
category: "palindromes"
difficulty: "Intermediate"
pattern: "Mirroring + carry"
language: "C++17"
---

# Next Smallest Palindrome

Part of **Palindrome Problems**. Difficulty is a study estimate, not an external platform rating.

## Problem

You are given a number 'N' in the form of a string 'S', your task is to find the smallest number strictly greater than the given number 'N' which is a palindrome.

## Recognition cue

Find the smallest numeric palindrome strictly greater than a numeric string.

## Core idea

Mirror the left half first; if that is not strictly greater, increment the left-plus-middle prefix and mirror again.

## Invariant to remember

The mirrored candidate is the smallest palindrome with the current leading half; carry changes only that prefix.

## Complexity

O(n) time, O(n) space.

## Edge cases to rehearse

- All nines
- even and odd lengths
- candidate already greater
- carry across the middle
- empty input.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/palindromes/next-palindrome.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Sample Input 1:
4
1221
Sample Output 1:
1331
Explanation for sample input 1:
The next smaller palindrome to 1221 is 1331, as it is strictly greater than 1221 and it reads the same from the front and back both.
```

```
Sample Input 2:
3
999
Sample Output 2:
1001
Explanation for sample input 1:
The next smaller palindrome to 999 is 1001, as it is strictly greater than 999 and it reads the same from the front and back both.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Given%20a%20string%2C%20find%20the%20next%20smallest%20palindrome.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
