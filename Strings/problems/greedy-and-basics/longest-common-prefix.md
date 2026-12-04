---
title: "Longest Common Prefix"
category: "greedy-and-basics"
difficulty: "Foundational"
pattern: "Prefix shrinking"
language: "C++17"
---

# Longest Common Prefix

Part of **Greedy & String Basics**. Difficulty is a study estimate, not an external platform rating.

## Problem

Write a function to find the longest common prefix string amongst an array of strings.

If there is no common prefix, return an empty string "".

## Recognition cue

Find the longest prefix shared by every string in a collection.

## Core idea

Start with the first string and shrink the candidate prefix against each subsequent string.

## Invariant to remember

After processing each string, prefix is exactly the common prefix of all strings seen so far.

## Complexity

O(total characters compared) time, O(K) extra space for the prefix copy.

## Edge cases to rehearse

- Empty collection
- empty string
- one string
- no common first character.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/greedy-and-basics/longest-common-prefix.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: strs = ["flower","flow","flight"]
Output: "fl"
```
```
Input: strs = ["dog","racecar","car"]
Output: ""
Explanation: There is no common prefix among the input strings.

```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Longest%20Common%20Prefix.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
