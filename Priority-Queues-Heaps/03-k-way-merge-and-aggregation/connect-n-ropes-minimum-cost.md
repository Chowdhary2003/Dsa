---
id: connect-n-ropes-minimum-cost
topic: 03-k-way-merge-and-aggregation
pattern: "Repeated two-minimum extraction"
difficulty: Easy
language: C++
source-preserved: true
review-status: see CODE-REVIEW.md
---

# Connect N Ropes With Minimum Cost

## Problem statement

> **Inferred summary:** Given the lengths of ropes, repeatedly connect the two shortest ropes. The cost of each connection is the sum of their lengths; return the minimum total cost needed to connect all ropes.
>
> The original C++ file did not include a complete problem statement; this summary is inferred from the file name and implementation.

## C++ implementation

```cpp
/*
    Time Complexity : O(N * log(N))
    Space Complexity : O(N)

    where N is the number of ropes given initially
*/

#include <queue>
#include <vector>

int connectRopes(int *arr, int n)
{
    // Initialize final cost variable
    int finalCost = 0;

    // Declaring a minHeap
    priority_queue<int, vector<int>, greater<int>> minHeap;

    // Inserting all ropes to the minHeap
    for (int i = 0; i < n; i++)
    {
        minHeap.push(arr[i]);
    }

    // Merge until there is only one rope left in minHeap
    while (minHeap.size() > 1)
    {
        // Extract the smallest rope
        int smallest = minHeap.top();
        minHeap.pop();

        // Extract the second smallest rope
        int secondSmallest = minHeap.top();
        minHeap.pop();

        // Add cost of merging these two ropes to final answer
        finalCost += (smallest + secondSmallest);

        // Insert the combined rope back in the minHeap
        minHeap.push(smallest + secondSmallest);
    }

    // Return the finalCost
    return finalCost;
}
```


---

## Learning checkpoint

**Pattern:** Repeated two-minimum extraction

**Core idea:** Repeatedly join the two shortest ropes; put the combined rope back into a min-heap.

**Invariant to remember:** The min-heap stores the lengths of all currently unmerged ropes, and each greedy merge takes the two smallest.

**Pitfalls and review notes:** The snippet needs `using namespace std` or qualified names, plus `<functional>` for `greater`. Consider `long long` for accumulated cost and intermediate lengths when constraints are large.

**Active-recall question:** Why is merging the two shortest ropes optimal at each step?

**Suggested revision:** Explain the invariant aloud, then reproduce the core heap operations or greedy decision without looking at the saved code.
