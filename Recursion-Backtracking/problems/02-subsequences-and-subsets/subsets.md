---
title: "Subsets"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "subsets", "power-set"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Subsets

## Original solution notes

***Problem:***
```
Given an integer array nums of unique elements, return all possible subsets (the power set).

The solution set must not contain duplicate subsets. Return the solution in any order.
```



***Complexity:***
```
       Time Complexity: O(n×2ⁿ)
       Space Complexity: O(n×2ⁿ)
```



***Code:***
```cpp
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> subsets(const std::vector<int>& nums) {
        std::vector<std::vector<int>> result;
        std::vector<int> current;
        backtrack(nums, 0, current, result);
        return result;
    }

private:
    void backtrack(const std::vector<int>& nums, int index,
                   std::vector<int>& current,
                   std::vector<std::vector<int>>& result) {
        // At each recursion, add the current subset to the results
        result.push_back(current);

        // Try adding each remaining element starting from index
        for (int i = index; i < (int)nums.size(); ++i) {
            current.push_back(nums[i]);
            backtrack(nums, i + 1, current, result);
            current.pop_back(); // backtrack
        }
    }
};
```


***Testcases:***
```
Input: nums = [1,2,3]
Output: [[],[1],[2],[1,2],[3],[1,3],[2,3],[1,2,3]]
```

```
Input: nums = [0]
Output: [[],[0]]
```

## Learning card

**Pattern:** recursion, include-exclude, subsets, power-set

**What to focus on:** Compare the include/exclude formulation with the start-index loop formulation; both enumerate the power set.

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
