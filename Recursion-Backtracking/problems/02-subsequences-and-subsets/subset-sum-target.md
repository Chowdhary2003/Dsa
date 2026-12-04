---
title: "Subset sum equals to target"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "subset-sum", "decision-search"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Subset sum equals to target

## Original solution notes

***Problem:***
```
Given an array arr of n integers and an integer target, determine if there is a subset of the given array with a sum equal to the given target.
```



***Complexity:***
```
       Time Complexity: O(n * target)
       Space Complexity: O(target)
```



***Code:***
```cpp
#include <iostream>
#include <vector>
#include <numeric>

bool isSubsetSum(const std::vector<int>& arr, int target) {
    if (target < 0) return false;  // Early rejection for negative target

    int n = arr.size();

    // Optimization: if target is negative or larger than sum, impossible
    int totalSum = std::accumulate(arr.begin(), arr.end(), 0);
    if (target > totalSum || target < 0) return false;  // Early pruning

    // dp[i] = whether a subset can form sum i
    std::vector<bool> dp(target + 1, false);
    dp[0] = true; // Empty subset always forms sum 0

    for (int num : arr) {
        if (num > target) continue; // small optimization to skip large numbers
        // Traverse backward to prevent reusing the same element
        for (int t = target; t >= num; --t) {
            dp[t] = dp[t] || dp[t - num];
        }
    }

    return dp[target];
}
```


***Testcases:***
```
Input: arr = [1, 2, 7, 3], target = 6
Output: True
Explanation: There is a subset (1, 2, 3) with sum 6.
```

```
Input: arr = [2, 3, 5], target = 6
Output: False
Explanation: There is no subset with sum 6.
```

## Learning card

**Pattern:** recursion, include-exclude, subset-sum, decision-search

**What to focus on:** Define whether values can be negative; pruning based on a running sum is only valid under suitable constraints.

**Active recall — answer before opening the implementation:**
- [ ] State the recursive function's purpose and the meaning of every parameter.
- [ ] Write the base case and explain why it is correct.
- [ ] List the choices/transitions and show how each call makes progress.
- [ ] Identify state that must be restored after a recursive call, if applicable.
- [ ] Derive time and auxiliary-space complexity; separate output storage from working space.
- [ ] Reimplement the solution from memory and dry-run at least one edge case.

## Revision tracker

- [ ] Day 0 — Understand the pattern and implement once.
- [ ] Day 1 — Reconstruct the approach without notes.
- [ ] Day 3 — Re-solve without hints and explain complexity.
- [ ] Day 7 — Solve a variation or explain a closely related problem.
- [ ] Day 14 — Timed re-solve from a blank editor.
- [ ] Day 30 — Mixed revision; compare with related patterns.

**Review status:** Not reviewed yet. Update the front matter after validating the explanation and implementation.
