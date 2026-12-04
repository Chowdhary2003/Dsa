# Maximum in Subarrays of length K

> **Pattern:** Monotonic decreasing deque of indices  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given an array and a window size k, output the maximum element in each contiguous subarray of length k. (Problem description inferred from the function name and implementation.)

## When to recognize this pattern

Print the maximum in each contiguous window of length k.

## Core idea

Same monotonic-deque technique as Sliding Maximum, but this note prints each answer rather than returning a vector.

## Window / data-structure invariant

Indices are increasing and their associated values are decreasing from front to back; the front is the maximum for the active window.

## Worked example

For [4,2,12,3,8], k = 3, print 12, 12, 12.

## Complexity

O(n) time; O(k) auxiliary deque space; output is streamed.

## Implementation

```cpp
/*
    Time Complexity - O(N)
    Space Complexity - O(K)

    where N is the length of the array and K is the size of subarrays
*/

#include <deque>
#include <iostream>

using namespace std;

void printSubarrayMax(int *arr, int n, int k)
{
    if (arr == nullptr || n <= 0 || k <= 0 || k > n)
    {
        return;
    }

    deque<int> indices;

    for (int i = 0; i < k; ++i)
    {
        while (!indices.empty() && arr[i] >= arr[indices.back()])
        {
            indices.pop_back();
        }

        indices.push_back(i);
    }

    cout << arr[indices.front()] << " ";

    for (int i = k; i < n; ++i)
    {
        while (!indices.empty() && indices.front() <= i - k)
        {
            indices.pop_front();
        }

        while (!indices.empty() && arr[i] >= arr[indices.back()])
        {
            indices.pop_back();
        }

        indices.push_back(i);

        cout << arr[indices.front()] << " ";
    }
}
```

## Edge cases and assumptions

The original function silently returns for n == 0 or k == 0; it also needs to reject k > n and negative k before its initialization loop. Keep the distinction from Sliding Maximum: this API prints instead of returning.

## Original examples

The uploaded note did not include explicit test cases. Add at least one normal case and one boundary case when practising this problem.

## Active-recall prompts

- [ ] How does this implementation differ from Sliding Maximum?
- [ ] When must expired indices be removed?
- [ ] Why is total deque work linear?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
