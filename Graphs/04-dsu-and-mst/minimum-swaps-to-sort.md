# Minimum Swaps to Sort

> **Pattern:** Permutation cycles · graph decomposition  
> **Section:** [Disjoint Set Union & Spanning Trees](../04-dsu-and-mst/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an array arr[] of distinct elements. Find the minimum number of swaps required to sort the array in strictly increasing order.

## Core idea

Map each element to its target sorted index. The position mapping forms a permutation; a cycle of length L requires L−1 swaps.

## Complexity

```text
Time Complexity: O(N log N)
       Space Complexity: O(N)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>  // for iota
#include <unordered_map>

int minSwapsToSort(const std::vector<int>& arr) {
    int n = (int)arr.size();
    if (n <= 1) return 0;

    // Pair each element with its index
    std::vector<std::pair<int, int>> sortedArr(n);
    for (int i = 0; i < n; ++i)
        sortedArr[i] = {arr[i], i};

    // Sort by element value
    std::sort(sortedArr.begin(), sortedArr.end(), 
              [](auto& a, auto& b) { return a.first < b.first; });

    // Visited array to track cycles
    std::vector<bool> visited(n, false);
    int swaps = 0;

    for (int i = 0; i < n; ++i) {
        // Already visited or already in correct place
        if (visited[i] || sortedArr[i].second == i)
            continue;

        // Detect cycle size
        int cycleSize = 0;
        int j = i;
        while (!visited[j]) {
            visited[j] = true;
            j = sortedArr[j].second;  // Move to next index in cycle
            ++cycleSize;
        }

        // Add (cycleSize - 1) swaps for this cycle
        if (cycleSize > 1)
            swaps += (cycleSize - 1);
    }

    return swaps;
}
```

## Examples and test cases

```
Input: arr[] = [2, 8, 5, 4]
Output: 1
Explanation: Swap 8 with 4 to get the sorted array.
```

```
Input: arr[] = [10, 19, 6, 3, 5]
Output: 2
Explanation: Swap 10 with 3 and 19 with 5 to get the sorted array.
```

```
Input: arr[] = [1, 3, 4, 5, 6]
Output: 0
Explanation: Input array is already sorted.
```

## Pitfalls and edge cases

- The source problem assumes distinct values. Duplicate values require careful target-index assignment and can change the optimization.

## Active-recall questions

- [ ] Why does a cycle of length L need L−1 swaps?
- [ ] How is the permutation constructed?
- [ ] Why do duplicates complicate the method?

## Related notes

- [Redundant Connection](../04-dsu-and-mst/redundant-connection.md)
- [Kruskal’s Minimum Spanning Tree](../04-dsu-and-mst/kruskals-minimum-spanning-tree.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
