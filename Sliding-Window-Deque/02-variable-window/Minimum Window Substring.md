# Minimum Window Substring

> **Pattern:** Variable-size window + frequency coverage  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given two strings s and t of lengths m and n respectively, return the minimum window substring of s such that every character in t (including duplicates) is included in the window. If there is no such substring, return the empty string "".

The testcases will be generated such that the answer is unique.

## When to recognize this pattern

Find the shortest substring containing every required character with multiplicity.

## Core idea

Count required frequencies. Expand right until every required character count is met (formed == required), then shrink left while coverage remains valid, updating the best answer.

## Window / data-structure invariant

formed counts how many distinct required character kinds currently meet their target frequency.

## Worked example

For s = "ADOBECODEBANC", t = "ABC", the first valid window is larger than necessary. Shrinking while coverage stays complete eventually finds "BANC".

## Complexity

O(m+n) expected time; O(Σ) auxiliary space, where Σ is the number of distinct characters stored in the maps.

## Implementation

```cpp
#include <string>
#include <unordered_map>
#include <climits>

using namespace std;

string minWindow(string s, string t) {
    if (s.empty() || t.empty() || t.size() > s.size()) return "";

    unordered_map<char, int> targetFreq;
    for (char c : t) targetFreq[c]++;

    unordered_map<char, int> windowFreq;
    int required = targetFreq.size();
    int formed = 0;
    
    int left = 0, right = 0;
    int minLen = INT_MAX;
    int startIdx = 0;

    while (right < s.size()) {
        char c = s[right];
        windowFreq[c]++;
        
        if (targetFreq.count(c) && windowFreq[c] == targetFreq[c]) {
            formed++;
        }

        while (left <= right && formed == required) {
            if (right - left + 1 < minLen) {
                minLen = right - left + 1;
                startIdx = left;
            }

            char leftChar = s[left];
            windowFreq[leftChar]--;
            if (targetFreq.count(leftChar) && windowFreq[leftChar] < targetFreq[leftChar]) {
                formed--;
            }
            left++;
        }

        right++;
    }

    return (minLen == INT_MAX) ? "" : s.substr(startIdx, minLen);
}
```

## Edge cases and assumptions

Multiplicity matters: if t contains two copies of a character, one copy in the window is insufficient. Only increase formed when a target count reaches its exact requirement; decrease it when shrinking below that requirement.

## Original examples

```text
Input: s = "ADOBECODEBANC", t = "ABC"
Output: "BANC"
Explanation: The minimum window substring "BANC" includes 'A', 'B', and 'C' from string t.
```

## Active-recall prompts

- [ ] What does formed count: characters or character kinds?
- [ ] Why must target multiplicities be respected?
- [ ] When is it safe to advance left?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
