---
title: "Group Anagrams"
category: "frequency-and-hashing"
difficulty: "Intermediate"
pattern: "Canonical key / hashing"
language: "C++17"
---

# Group Anagrams

Part of **Frequency Counting & Hashing**. Difficulty is a study estimate, not an external platform rating.

## Problem

You have been given an array/list of strings 'inputStr'. You are supposed to return the strings as groups of anagrams such that strings belonging to a particular group are anagrams of one another.

An anagram is a word or phrase formed by rearranging the letters of a different word or phrase. We can generalize this in string processing by saying that an anagram of a string is another string with the same quantity of each character in it, in any order.

Note:
The order in which the groups and members of the groups are printed does not matter.

## Recognition cue

Group strings that contain the same multiset of characters.

## Core idea

Sort a copy of each string to produce a canonical key, then append the original to that key’s group.

## Invariant to remember

Strings with the same sorted character sequence are anagrams.

## Complexity

O(N·K log K) time, O(N·K) storage for N strings of average length K.

## Edge cases to rehearse

- Empty list
- empty strings
- repeated anagrams
- case and punctuation assumptions.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/frequency-and-hashing/group-anagrams.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
For example:
inputStr = {"eat","tea","tan","ate","nat","bat"}
Here {“tea”, “ate”,” eat”} and {“nat”, “tan”} are grouped as anagrams. Since there is no such string in “inputStr” which can be an anagram of “bat”, thus, “bat” will be the only member in its group.
```

```
Sample Input 1:
4
abab baba aabb abbc
5
aecd bcda acbd abdc acda
Sample Output 1 :
aabb abab baba
abbc
abdc acbd bcda
acda
aecd
Explanation of the Sample Input 1 :
In the first test case, in the first group ["aabb", "abab", "baba"], all the strings are anagrams of one another and in the second group ["abbc"] has no anagram, so it's the only member in its group.

In the second test case, in the first group ["abdc", "acbd", "bcda"] all the strings are anagrams of one another, and in second and third group, both ["acda"] and ["aecd"] have no anagram, so they are the only member in their group 
```

```
Sample Input 2:
6
eat tea tan ate nat bat
5
cat dog tac god act
Sample Output 2 :
ate eat tea 
bat
nat tan
act cat tac
dog god
Explanation of the Sample Input 2 :
In the first test case, in the first group ["ate", "eat", "tea"] and the third group [“nat”, “tan”], all the strings are anagrams of one another and in the second group ["bat"] has no anagram, so it's the only member in its group and, 

In the second test case, in the first group ["act", "cat", "tac"] and in the second group ["dog", "god"], all the strings are anagrams of one another.
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Group%20Anagrams.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
