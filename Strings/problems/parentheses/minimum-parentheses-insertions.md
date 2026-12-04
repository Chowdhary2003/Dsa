---
title: "Minimum Parentheses Insertions"
category: "parentheses"
difficulty: "Foundational"
pattern: "Balance + unmatched closes"
language: "C++17"
---

# Minimum Parentheses Insertions

Part of **Parentheses & Balance**. Difficulty is a study estimate, not an external platform rating.

## Problem

A parentheses string is valid if and only if:
- It is the empty string,
- It can be written as AB (A concatenated with B), where A and B are valid strings, or
- It can be written as (A), where A is a valid string.

You are given a parentheses string s. In one move, you can insert a parenthesis at any position of the string.
- For example, if s = "()))", you can insert an opening parenthesis to be "(()))" or a closing parenthesis to be "())))".

Return the minimum number of moves required to make s valid.

## Recognition cue

Find the minimum number of parentheses that must be inserted to make a parentheses string valid.

## Core idea

Track unmatched opens; when a close has no matching open, count an insertion; add remaining opens at the end.

## Invariant to remember

The balance is the number of unmatched opens; insertions counts unmatched closes already encountered.

## Complexity

O(n) time, O(1) extra space.

## Edge cases to rehearse

- Already valid
- all opens
- all closes
- empty string
- input contains only parentheses.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parentheses/minimum-parentheses-insertions.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "())"
Output: 1
```

```
Input: s = "((("
Output: 3
```

```
Sample Input 1:
)((()
((
Sample Output 1:
3
2
```

![Screenshot 2025-06-04 184204](https://github.com/user-attachments/assets/9bc459e7-2dc7-4631-8d26-97b8594d31cf)


![Screenshot 2025-06-04 184214](https://github.com/user-attachments/assets/0c54ff41-2242-4fcc-9a98-3a6ada0131e3)

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Minimum%20Parentheses.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
