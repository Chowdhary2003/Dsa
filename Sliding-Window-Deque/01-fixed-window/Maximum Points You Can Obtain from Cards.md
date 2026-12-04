# Maximum Points You Can Obtain from Cards

> **Pattern:** Fixed-size window on the complement  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

There are several cards arranged in a row, and each card has an associated number of points. The points are given in the integer array cardPoints.

In one step, you can take one card from the beginning or from the end of the row. You have to take exactly k cards.

Your score is the sum of the points of the cards you have taken.

Given the integer array cardPoints and the integer k, return the maximum score you can obtain.

## When to recognize this pattern

Choose exactly k values from the two ends of an array.

## Core idea

Taking k cards from the ends is equivalent to leaving one contiguous middle block of length n-k. Compute the total sum and subtract the minimum sum among all windows of that length.

## Window / data-structure invariant

currentSum always represents one contiguous subarray of length n-k.

## Worked example

For [1,2,3,4,5,6,1], k = 3: total = 22. The unchosen block has length 4; its minimum sum is 10 ([2,3,4,5]), so the best score is 22 - 10 = 12.

## Complexity

O(n) time; O(1) auxiliary space.

## Implementation

```cpp
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int maxScore(const vector<int>& cardPoints, int k) {
    int n = static_cast<int>(cardPoints.size());
    if (k < 0 || k > n) return 0;
    int windowSize = n - k;
    
    int total = accumulate(cardPoints.begin(), cardPoints.end(), 0);

    // Edge case: if k == n, take all cards
    if (windowSize == 0) return total;

    // Find the minimum sum of any subarray of length windowSize
    int currentSum = 0;
    for (int i = 0; i < windowSize; ++i)
        currentSum += cardPoints[i];

    int minSubarraySum = currentSum;

    for (int i = windowSize; i < n; ++i) {
        currentSum += cardPoints[i] - cardPoints[i - windowSize];
        minSubarraySum = min(minSubarraySum, currentSum);
    }

    return total - minSubarraySum;
}
```

## Edge cases and assumptions

Handle k = n (the kept middle window has length zero), and reject or define behavior for k outside [0,n]. The complement is contiguous because only the two ends can be picked.

## Original examples

```text
Input: cardPoints = [1,2,3,4,5,6,1], k = 3
Output: 12
Explanation: After the first step, your score will always be 1. However, choosing the rightmost card first will maximize your total score. The optimal strategy is to take the three cards on the right, giving a final score of 1 + 6 + 5 = 12.
```

## Active-recall prompts

- [ ] Why is the unchosen set contiguous?
- [ ] Why do we minimize rather than maximize the middle window?
- [ ] What happens when k = 0 or k = n?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
