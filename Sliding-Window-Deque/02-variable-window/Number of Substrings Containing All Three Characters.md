# Number of Substrings Containing All Three Characters

> **Pattern:** Variable-size window + count valid suffixes  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given a string s consisting only of characters a, b and c.

Return the number of substrings containing at least one occurrence of all these characters a, b and c.

## When to recognize this pattern

Count substrings containing at least one a, b, and c.

## Core idea

For each right endpoint, expand until the current window contains all three characters. Each valid left boundary removed from that point contributes n-right substrings, because every extension to the right remains valid.

## Window / data-structure invariant

Before each shrink, the current window contains a, b, and c; after removing left, it may cease to be valid and the loop stops.

## Worked example

For "abc", when right reaches index 2, the window contains all three letters; add 3-2 = 1. There are no other valid starts, so the answer is 1.

## Complexity

O(n) time; O(1) auxiliary space because the alphabet is fixed to {a,b,c}.

## Implementation

```cpp
#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

int countSubstringsWithABC(const string& s) {
    int n = s.size();
    unordered_map<char, int> freq;
    int count = 0;
    int left = 0;

    for (int right = 0; right < n; ++right) {
        ++freq[s[right]];

        // Shrink the window from the left while all three chars are present
        while (freq['a'] > 0 && freq['b'] > 0 && freq['c'] > 0) {
            // All substrings from current 'right' to end are valid
            count += (n - right);
            --freq[s[left++]];
        }
    }
    return count;
}
```

## Edge cases and assumptions

This counting trick adds n-right, not 1: once [left,right] contains all three, every substring [left,end] for end >= right is valid.

## Original examples

```text
Input: s = "abcabc"
Output: 10
Explanation: The substrings containing at least one occurrence of the characters a, b and c are "abc", "abca", "abcab", "abcabc", "bca", "bcab", "bcabc", "cab", "cabc" and "abc" (again).
```

## Active-recall prompts

- [ ] Why does one valid window contribute n-right substrings?
- [ ] Why is the auxiliary space O(1)?
- [ ] What changes if the input alphabet is not restricted to a,b,c?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
