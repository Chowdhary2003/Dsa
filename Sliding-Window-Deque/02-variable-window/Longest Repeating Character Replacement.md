# Longest Repeating Character Replacement

> **Pattern:** Variable-size window + frequency maximum  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

You are given a string s and an integer k. You can choose any character of the string and change it to any other uppercase English character. You can perform this operation at most k times.

Return the length of the longest substring containing the same letter you can get after performing the above operations.

## When to recognize this pattern

Find the longest substring that can be made uniform using at most k replacements.

## Core idea

For a window of length L, keep its most frequent character and replace all other L-maxFreq characters. The window is feasible when L-maxFreq <= k.

## Window / data-structure invariant

The maintained window length is the candidate answer; maxFreq is a non-decreasing upper bound on the maximum frequency observed while expanding.

## Worked example

For "AABABBA", k = 1: a window like "AABA" has length 4 and max frequency 3, so one replacement is enough. A length-5 window would need at least 2 replacements.

## Complexity

O(n) time; O(1) auxiliary space for the 26 uppercase English letters.

## Implementation

```cpp
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int characterReplacement(const string& s, int k) {
    vector<int> freq(26, 0);  // frequency of letters A-Z
    int left = 0;
    int maxFreq = 0;
    int result = 0;

    for (int right = 0; right < s.size(); ++right) {
        int idx = s[right] - 'A';
        freq[idx]++;
        maxFreq = std::max(maxFreq, freq[idx]);

        // If more than k replacements are needed, shrink the window
        while ((right - left + 1) - maxFreq > k) {
            freq[s[left] - 'A']--;
            ++left;
        }

        result = max(result, right - left + 1);
    }

    return result;
}
```

## Edge cases and assumptions

The code intentionally does not decrease maxFreq when the left edge moves. This stale maximum is a common optimized technique for the length-only answer; do not reuse it blindly when the exact current-window frequency or substring is needed. Input is assumed to contain A-Z.

## Original examples

```text
Input: s = "ABAB", k = 2
Output: 4
Explanation: Replace the two 'A's with two 'B's or vice versa.
```

## Active-recall prompts

- [ ] Why is L-maxFreq the number of replacements needed?
- [ ] Why can maxFreq remain stale in this length-only solution?
- [ ] What changes if the task asks for the actual substring?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
