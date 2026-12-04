# Smallest Subarray With K Distinct Elements

> **Pattern:** Variable-size window + frequency map + exact distinct count  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given an array and an integer k, find the smallest contiguous subarray containing exactly k distinct elements, and return its start and end indices. If no such subarray exists, the implementation returns [-1]. (Problem description inferred from the function name and implementation.)

## When to recognize this pattern

Find the shortest contiguous subarray containing exactly k distinct values.

## Core idea

Expand right while tracking frequencies. Whenever the map has exactly k keys, record the current interval and repeatedly remove from the left to find the shortest interval for that right boundary.

## Window / data-structure invariant

The map represents the current interval; map.size() is its distinct-value count.

## Worked example

For [1,2,1,3,4], k = 3: [1,2,1,3] is a candidate; shrinking from the left gives [2,1,3], which is shorter and still has 3 distinct values.

## Complexity

O(n) expected time; O(k) auxiliary space for the frequency map (the active window is shrunk as soon as it reaches k distinct values).

## Implementation

```cpp
/*
    Time Complexity: O(N)
    Space Complexity: O(N)

    where 'N' is the size of input array
*/

#include <unordered_map>
#include <vector>

using namespace std;

vector<int> smallestSubarrayWithKDistinct(vector<int> &arr, int k)
{
    if (k <= 0) return {-1};
	
	int n = arr.size();
	
    /*
    start := start index of resultant subarray
    end  := end index of resultant subarray
    */
    int start = 0, end = n;

    unordered_map<int, int> map;

    /*
    i := start index of current subarray
    j := next index to the end of current subarray
    */
    int i = 0, j = 0;
    while (j < n)
    {
        //Add the current element to the map
        map[arr[j]]++;
        j++;
        
        /*
        If set contains exactly k elements, 
        consider subarray[i, j - 1], if it is smaller in size than the current resultant subarray 
        and keep removing left most elements
        */
        
        while (map.size() == k)
        {
            if (j - 1 - i < end - start)
            {
                start = i;
                end = j - 1;
            }

            //Remove elements from left
            if (map[arr[i]] == 1)
            {
                map.erase(arr[i]);
            }
            else
            {
                map[arr[i]]--;
            }

            i++;
        }
    }
    
    // Initialize array to store result
    vector<int> ans;

    // There is no subarray with K distinct elements
    if (end == n)
    {
        ans.push_back(-1);
    }
    else
    {
        //Subarray found
        ans.push_back(start);
        ans.push_back(end);
    }
    
    return ans;
}
```

## Edge cases and assumptions

The distinct count increases by at most one when the right edge advances. As soon as it reaches k, the code records candidates and shrinks until the count drops below k; this prevents the active map from growing beyond k. Validate k > 0. The returned endpoints are zero-based and inclusive; [-1] means not found.

## Original examples

The uploaded note did not include explicit test cases. Add at least one normal case and one boundary case when practising this problem.

## Active-recall prompts

- [ ] Are returned endpoints inclusive or half-open?
- [ ] Why is the map size the distinct count?
- [ ] Why do we keep shrinking after reaching exactly k?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
