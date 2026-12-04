# Binary Subarrays With Sum

> **Pattern:** Prefix sum + frequency map  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given a binary array nums and an integer goal, return the number of non-empty subarrays with a sum goal.

A subarray is a contiguous part of the array.

## When to recognize this pattern

Count contiguous subarrays whose sum equals a target in a binary array.

## Core idea

For each current prefix sum S, every earlier prefix sum S-goal identifies a subarray ending here with the desired sum. Store the number of times each prefix sum has occurred.

## Window / data-structure invariant

prefixCount[p] is the number of prefix boundaries seen so far whose prefix sum is p; seed prefixCount[0] = 1 for the empty prefix.

## Worked example

For [1,0,1,0,1], goal = 2, the matching subarrays are counted when the running sum reaches 2, 2, 3, and 3; the total is 4.

## Complexity

O(n) expected time; O(n) auxiliary space.

## Implementation

```cpp
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int numSubarraysWithSum(const vector<int>& nums, int goal) {
        unordered_map<int, int> prefixCount;
        prefixCount[0] = 1; // Base case: sum 0 has occurred once.

        int currentSum = 0;
        int result = 0;

        for (int num : nums) {
            currentSum += num;

            // Count how many times we've seen (currentSum - goal)
            if (prefixCount.count(currentSum - goal)) {
                result += prefixCount[currentSum - goal];
            }

            // Record this prefix sum
            ++prefixCount[currentSum];
        }

        return result;
    }
};
```

## Edge cases and assumptions

The array must be binary for this particular problem statement, although the prefix-sum method also works for general integers. The result type is int in the stored implementation; use a wider type if constraints permit more than INT_MAX matching subarrays.

## Original examples

```text
Input: nums = [1,0,1,0,1], goal = 2
Output: 4
Explanation: The 4 subarrays are bolded and underlined below:
[1,0,1,0,1]
[1,0,1,0,1]
[1,0,1,0,1]
[1,0,1,0,1]
```

## Active-recall prompts

- [ ] Why is prefixCount[0] initialized to 1?
- [ ] Why do we query before incrementing the current prefix frequency?
- [ ] What does currentSum-goal represent?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
