---
title: "Remove Outermost Parentheses"
category: "parentheses"
difficulty: "Foundational"
pattern: "Depth counter"
language: "C++17"
---

# Remove Outermost Parentheses

Part of **Parentheses & Balance**. Difficulty is a study estimate, not an external platform rating.

## Problem

Given a valid parentheses string s, consider its primitive decomposition: s = P1 + P2 + ... + Pk, where Pi are primitive valid parentheses strings.

Return s after removing the outermost parentheses of every primitive string in the primitive decomposition of s.

## Recognition cue

Remove the outermost pair from every primitive valid-parentheses component.

## Core idea

Append an opening bracket only when already inside a primitive; decrement before deciding whether to append a closing bracket.

## Invariant to remember

The balance before an opening or after a closing tells whether that bracket is an outer boundary.

## Complexity

O(n) time, O(n) output space.

## Edge cases to rehearse

- Empty string
- multiple primitives
- nested primitives
- valid-input assumption.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parentheses/remove-outermost-parentheses.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "(()())(())"
Output: "()()()"
Explanation: 
The input string is "(()())(())", with primitive decomposition "(()())" + "(())".
After removing outer parentheses of each part, this is "()()" + "()" = "()()()".
```
```
Input: s = "(()())(())(()(()))"
Output: "()()()()(())"
Explanation: 
The input string is "(()())(())(()(()))", with primitive decomposition "(()())" + "(())" + "(()(()))".
After removing outer parentheses of each part, this is "()()" + "()" + "()(())" = "()()()()(())".
```
```
Input: s = "()()"
Output: ""
Explanation: 
The input string is "()()", with primitive decomposition "()" + "()".
After removing outer parentheses of each part, this is "" + "" = "".

```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Remove%20Outermost%20Parentheses.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
