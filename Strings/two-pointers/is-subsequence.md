---
title: "Is Subsequence"
category: "two-pointers"
difficulty: "Foundational"
pattern: "Two pointers"
language: "C++17"
---

# Is Subsequence

Part of **Two Pointers**. Difficulty is a study estimate, not an external platform rating.

## Problem

You have been given two strings ‘STR1’ and ‘STR2’.

Your task is to find if ‘STR1’ is a subsequence of ‘STR2’.

A subsequence of a string is a new string that can be derived from the original string by deleting some characters (can be none) without changing the relative ordering of other characters.

## Recognition cue

Determine whether one string can be obtained from another by deleting characters without reordering.

## Core idea

Advance the candidate pointer only on a match; always advance the text pointer.

## Invariant to remember

The matched prefix of the candidate is a subsequence of the processed text prefix.

## Complexity

O(n + m) time, O(1) extra space.

## Edge cases to rehearse

- Empty candidate
- candidate longer than text
- repeated characters
- full match.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/two-pointers/is-subsequence.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Example:
‘ACE’ is a subsequence of ‘ABCDE’ because ‘ACE’ can be formed by deleting ‘B’ and ‘D’ without changing the relative order of characters. ‘ADB’ is not a subsequence of ‘ABCDE’ because we can get ‘ABD’ from ‘ABCDE’ but not ‘ADB’ and in ‘ADB’ relative order of ‘B’ and ‘D’ are different from original strings.
```


![Screenshot 2025-06-10 101703](https://github.com/user-attachments/assets/06bd0497-f537-4d91-a22f-6b6b7a087284)


```
Sample Input 1:
AE
BADE
AB
AC
Sample Output 1:
True
False
Explanation of sample input 1:
Test Case 1:

String ‘STR1’ is ‘AE’ and ‘STR2’ is ‘BADE’. All possible subsequences of ‘BADE’ are-

‘B’, ‘A’, ‘D’, ‘E’, ‘BA’, ‘BD’, ‘BE’, ‘AD’, ‘AE’, ‘DE’, ‘BAD’, ‘BAE’, ‘BDE’, ‘ADE’, ‘BADE’.
Hence ‘AE’ one of the subsequences of ‘BADE’
```

```
Test case 2:

String  ‘STR1’ is ‘AB’ and ‘STR2’ is ‘AC’.
There is no way to get string ‘AB’ from string ‘AC’ as character ‘B’ doesn’t exist in string ‘AC’.
Sample Input 2:
CB
BCDE
ABC
AHBDGC
Sample Output 2:
False
True
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Is%20SubSequence.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
