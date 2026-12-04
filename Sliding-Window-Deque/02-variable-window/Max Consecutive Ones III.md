# Max Consecutive Ones III

> **Pattern:** Variable-size window + violation count  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given a binary array nums and an integer k, return the maximum number of consecutive 1's in the array if you can flip at most k 0's.

## When to recognize this pattern

Find the longest subarray containing at most k zeroes.

## Core idea

Expand right, count zeroes, and move left until the number of zeroes is at most k. The longest valid window seen is the answer.

## Window / data-structure invariant

zeroCount equals the number of zeroes in nums[left..right], and zeroCount <= k after shrinking.

## Worked example

For [1,1,1,0,0,0,1,1,1,1,0] and k = 2, the best valid window has length 6.

## Complexity

O(n) time; O(1) auxiliary space.

## Implementation

```cpp
#include <vector>
#include <algorithm>

using namespace std;

int longestOnes(const vector<int>& nums, int k) {
    if (k < 0) return 0;
    int left = 0, maxLen = 0, zeroCount = 0;

    for (int right = 0; right < nums.size(); ++right) {
        if (nums[right] == 0)
            ++zeroCount;

        // Shrink the window if too many 0s
        while (zeroCount > k) {
            if (nums[left] == 0)
                --zeroCount;
            ++left;
        }

        maxLen = max(maxLen, right - left + 1);
    }

    return maxLen;
}
```

## Edge cases and assumptions

The input is binary. k must be non-negative. Shrink in a while loop because a single left move may not restore validity.

## Original examples

```text
Input: nums = [1,1,1,0,0,0,1,1,1,1,0], k = 2
Output: 6
Explanation: [1,1,1,0,0,1,1,1,1,1,1]
Bolded numbers were flipped from 0 to 1. The longest subarray is underlined.
```

## Active-recall prompts

- [ ] What makes the window invalid?
- [ ] Why can each pointer move at most n times?
- [ ] Why is this O(n), not O(n^2)?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
