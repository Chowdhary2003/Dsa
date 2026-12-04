# Count Number of Nice Subarrays

> **Pattern:** Transform to prefix count + frequency map  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given an array of integers nums and an integer k. A continuous subarray is called nice if there are k odd numbers on it.

Return the number of nice sub-arrays.

## When to recognize this pattern

Count subarrays containing exactly k odd numbers.

## Core idea

Treat the number of odd values as a prefix sum. For each position, count earlier prefixes with oddCount-k.

## Window / data-structure invariant

prefixCount[x] stores how many earlier prefixes contain exactly x odd values.

## Worked example

For [1,1,2,1,1], k = 3, the count is 2: [1,1,2,1] and [1,2,1,1].

## Complexity

O(n) expected time; O(n) auxiliary space.

## Implementation

```cpp
#include <vector>
#include <unordered_map>

using namespace std;

class Solution {
public:
    int numberOfSubarrays(vector<int>& nums, int k) {
        unordered_map<int, int> prefixCount;
        prefixCount[0] = 1; // base case: 0 odd numbers before start

        int oddCount = 0;
        int result = 0;

        for (int num : nums) {
            if (num % 2 != 0) {
                ++oddCount;
            }
            // Count how many times we've seen oddCount - k
            result += prefixCount[oddCount - k];
            // Record this oddCount in the map
            ++prefixCount[oddCount];
        }

        return result;
    }
};
```

## Edge cases and assumptions

Use num % 2 != 0 to classify negative odd values correctly in C++; the original code uses num % 2 == 1 and therefore assumes non-negative/positive inputs. The stored solution has been made robust for negative odd integers.

## Original examples

```text
Input: nums = [1,1,2,1,1], k = 3
Output: 2
Explanation: The only sub-arrays with 3 odd numbers are [1,1,2,1] and [1,2,1,1].
```

## Active-recall prompts

- [ ] What prefix quantity replaces the usual sum?
- [ ] Why does oddCount-k identify a valid starting prefix?
- [ ] How should negative odd values be tested in C++?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
