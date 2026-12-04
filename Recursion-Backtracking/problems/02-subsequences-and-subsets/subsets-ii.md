---
title: "Subsets II"
topic: "Subsequences & subsets"
tags: ["backtracking", "subsets", "duplicate-skipping", "sorting"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Subsets II

## Original solution notes

***Problem:***
```
Given an integer array nums that may contain duplicates, return all possible subsets (the power set).

The solution set must not contain duplicate subsets. Return the solution in any order.
```



***Complexity:***
```
       Time Complexity: O(2^n * n)
       Space Complexity: O(n), O(2^n * n)
```



***Code:***
```cpp
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> subsetsWithDup(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> path;
        sort(nums.begin(), nums.end()); // Sort to handle duplicates easily
        backtrack(nums, 0, path, result);
        return result;
    }

private:
    void backtrack(const vector<int>& nums, int start, vector<int>& path, vector<vector<int>>& result) {
        // Add current subset
        result.push_back(path);
        
        for (int i = start; i < (int)nums.size(); ++i) {
            // Skip duplicates: if current is same as previous and previous was not chosen at this depth
            if (i > start && nums[i] == nums[i - 1]) {
                continue;
            }
            
            path.push_back(nums[i]);
            backtrack(nums, i + 1, path, result);
            path.pop_back();
        }
    }
};
```


***Testcases:***
```
Input: nums = [1,2,2]
Output: [[],[1],[1,2],[1,2,2],[2],[2,2]]
```

```
Input: nums = [0]
Output: [[],[0]]
```

## Learning card

**Pattern:** backtracking, subsets, duplicate-skipping, sorting

**What to focus on:** Explain why sorting plus same-depth duplicate skipping avoids duplicate subsets without removing valid repeated values.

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
