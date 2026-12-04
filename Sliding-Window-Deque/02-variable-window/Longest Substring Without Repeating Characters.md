# Longest Substring Without Repeating Characters

> **Pattern:** Variable-size window + last-seen index  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given a string s, find the length of the longest substring without duplicate characters.

## When to recognize this pattern

Find the longest contiguous substring with no repeated character.

## Core idea

Track the most recent index of each character. When the current character was last seen inside the current window, move left to one position after that occurrence.

## Window / data-structure invariant

The active window [left, right] contains no duplicate characters. left never moves backward.

## Worked example

For "abba": after processing the second b, left moves to index 2. The final a was last seen at index 0, which is outside the current window, so left stays at 2; the answer length is 2 ("ba").

## Complexity

O(n) expected time; O(min(n, alphabet size)) auxiliary space.

## Implementation

```cpp
#include <iostream>
#include <unordered_map>
#include <string>
#include <algorithm>

using namespace std;

int lengthOfLongestSubstring(const string& s) {
    unordered_map<char, int> lastSeen;
    int maxLength = 0;
    int left = 0; // Left end of the sliding window

    for (int right = 0; right < s.size(); ++right) {
        char c = s[right];
        
        // If the character was seen and is inside the current window
        if (lastSeen.count(c) && lastSeen[c] >= left) {
            left = lastSeen[c] + 1; // Move left past the previous occurrence
        }
        
        lastSeen[c] = right; // Update last seen index of current character
        maxLength = max(maxLength, right - left + 1); // Update max length
    }
    
    return maxLength;
}
```

## Edge cases and assumptions

Check lastSeen[c] >= left. A previous occurrence before left is stale and must not shrink the current window. This is a substring problem, not a subsequence problem.

## Original examples

```text
Input: s = "abcabcbb"
Output: 3
Explanation: The answer is "abc", with the length of 3.
```

## Active-recall prompts

- [ ] Why must left never move backward?
- [ ] Why is the >= left condition essential?
- [ ] What is the distinction between substring and subsequence?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
