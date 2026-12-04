# Count Distinct Element in Every K Size Window

> **Pattern:** Fixed-size window + frequency map  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given an array and a window size k, determine the number of distinct elements in each contiguous window of size k. (Problem description inferred from the function name and implementation.)

## When to recognize this pattern

For every contiguous window of a fixed length, report how many different values it contains.

## Core idea

Build the frequency map for the first window. For each move, remove the outgoing value, erase it when its count reaches zero, then add the incoming value. The map size is the number of distinct values.

## Window / data-structure invariant

The frequency map contains exactly the elements and counts in the current window of length k.

## Worked example

For [1, 2, 1, 3, 4] with k = 3: window [1,2,1] has 2 distinct values; slide out 1 and in 3 -> [2,1,3] has 3; slide out 2 and in 4 -> [1,3,4] has 3.

## Complexity

O(n) expected time; O(k) auxiliary space for the frequency map; O(n-k+1) output space.

## Implementation

```cpp
/*
    Time complexity: O(N)
    Space complexity: O(K)

    Where N denotes the number of elements in the array, and K denotes the size of the window.
*/

#include <unordered_map>
#include <vector>

using namespace std;

vector<int> countDistinctElements(vector<int> &arr, int k) 
{
    int n = static_cast<int>(arr.size());
    if (k <= 0 || k > n) return {};

    // Create an array to store the number of distinct elements in all windows
    vector <int> answer(n - k + 1);

    // Maintain a HashMap to store the frequency of elements in the current window
    unordered_map<int,int> hashMap;

    // Add the frequency of first K element in the HashMap
    for (int i = 0; i < k; i++) 
    {
        hashMap[arr[i]] = hashMap[arr[i]] + 1;
    }

    // Insert the number of distinct elements present in the first window in the array answer
    answer[0] = hashMap.size();

    //  Iterate through all remaining windows
    for (int index = k; index < n; index++) 
    {
        // Decrement the frequency of element in the HashMap by 1
        int element = arr[index - k];
        hashMap[element] -= 1;

        // Check if the frequency of element in the HashMap is 0
        if (hashMap[element] == 0) 
        {
            hashMap.erase(element);
        }

        // Increment the frequency of ARR[index] in the HashMap by 1
        hashMap[arr[index]] = hashMap[arr[index]] + 1;

        // Insert the number of distinct elements present in the window in the array answer
        int windowNumber = index - k + 1;
        answer[windowNumber] = hashMap.size();
    }

    // Return the array answer
    return answer;
}
```

## Edge cases and assumptions

Validate 1 <= k <= n before allocating the answer. Erase zero-frequency keys; otherwise map.size() counts values that are no longer in the window.

## Original examples

The uploaded note did not include explicit test cases. Add at least one normal case and one boundary case when practising this problem.

## Active-recall prompts

- [ ] Why must a key be erased when its frequency becomes zero?
- [ ] What does hashMap.size() represent at the end of each slide?
- [ ] What are the valid bounds for k?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
