# Sliding Maximum

> **Pattern:** Monotonic decreasing deque of indices  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given an array and a window size k, return the maximum value for every contiguous window of size k. (Problem description inferred from the function name and implementation.)

## When to recognize this pattern

Return the maximum for every fixed-size contiguous window.

## Core idea

Keep indices in a deque. Remove expired indices from the front; remove indices whose values are <= the incoming value from the back; the front index is the current maximum.

## Window / data-structure invariant

Deque indices increase from front to back, their values strictly decrease, and every stored index belongs to the current window.

## Worked example

For [1,3,-1,-3,5,3,6,7], k = 3, the window maxima are [3,3,5,5,6,7].

## Complexity

O(n) time because each index enters and leaves at most once; O(k) deque space plus O(n-k+1) result space.

## Implementation

```cpp
/*

    Time Complexity: O(N)
    Space Complexity: O(K)

    Where 'N' is the length of the array and,
    'K' is the length of the subarray.

*/

#include <deque>
#include <vector>

using namespace std;

vector <int> maxSlidingWindow(vector<int> arr, int n, int k){
    if (n != static_cast<int>(arr.size()) || k <= 0 || k > n) return {};
    int j = 0;
    vector<int> ans(n - k + 1);
    deque<int> deq;

    for (int i = 0; i < k; ++i){
       // If element >= deq.back() -> Can discard the tail since it's useless.
        while (!deq.empty() && arr[i] >= arr[deq.back()]){
            deq.pop_back();
        }
        deq.push_back(i);
    }

    for (int i = k; i < n; ++i){
        ans[j++] = arr[deq.front()];

        // Remove the elements which are out of this window.
        while ((!deq.empty()) && deq.front() <= i - k){
            deq.pop_front();
        }

        // If element >= deq.peekLast() -> Can discard the tail since it's useless.
        while ((!deq.empty()) && arr[i] >= arr[deq.back()]){
            deq.pop_back();
        }
        deq.push_back(i);
    }

    ans[j++] = arr[deq.front()];
    return ans;
}
```

## Edge cases and assumptions

Store indices, not just values, so expired elements can be identified. Guard 1 <= k <= n. Removing <= values keeps the newest equal maximum, which expires later.

## Original examples

The uploaded note did not include explicit test cases. Add at least one normal case and one boundary case when practising this problem.

## Active-recall prompts

- [ ] Why store indices rather than values?
- [ ] Why is the deque monotonic?
- [ ] Why can each element be pushed and popped only once?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
