# Subarrays with K Different Integers

> **Pattern:** At most K sliding window + subtraction  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given an integer array nums and an integer k, return the number of good subarrays of nums.

A good array is an array where the number of different integers in that array is exactly k.
- For example, [1,2,3,1,2] has 3 different integers: 1, 2, and 3.

A subarray is a contiguous part of an array.

## When to recognize this pattern

Count subarrays with exactly k distinct integers.

## Core idea

Count windows with at most k distinct values and subtract windows with at most k-1 distinct values: exactlyK = atMost(k) - atMost(k-1). For each right endpoint, all starts from left through right are valid, contributing right-left+1.

## Window / data-structure invariant

Inside atMostK, the current window has at most k distinct values after shrinking.

## Worked example

For [1,2,1,2,3], k = 2: atMost(2) = 12 and atMost(1) = 5, so exactly 2 distinct gives 7.

## Complexity

O(n) expected time; O(k) auxiliary space for the frequency map when k > 0 (bounded by O(n)).

## Implementation

```cpp
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        if (k <= 0) return 0;
        return atMostK(nums, k) - atMostK(nums, k - 1);
    }

private:
    int atMostK(const vector<int>& nums, int k) {
        unordered_map<int, int> freq;
        int left = 0, count = 0;

        for (int right = 0; right < nums.size(); ++right) {
            if (freq[nums[right]]++ == 0) {
                --k;  // New distinct number
            }

            while (k < 0) {  // Too many distinct elements
                if (--freq[nums[left]] == 0) {
                    ++k;
                }
                ++left;
            }

            count += right - left + 1;
        }

        return count;
    }
};
```

## Edge cases and assumptions

The atMost helper must return 0 for k < 0. Exact-k counting relies on a difference of two monotonic counts; direct enumeration of exact-k windows is more error-prone.

## Original examples

```text
Input: nums = [1,2,1,2,3], k = 2
Output: 7
Explanation: Subarrays formed with exactly 2 different integers: [1,2], [2,1], [1,2], [2,3], [1,2,1], [2,1,2], [1,2,1,2]
```

## Active-recall prompts

- [ ] Why does subtraction isolate exactly k?
- [ ] Why are there right-left+1 valid windows ending at right?
- [ ] Why does atMost(-1) need an explicit zero result?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
