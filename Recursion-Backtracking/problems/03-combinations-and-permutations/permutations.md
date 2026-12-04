---
title: "Permutations"
topic: "Combinations & permutations"
tags: ["backtracking", "permutations", "used-array", "choose-explore-unchoose"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Permutations

## Original solution notes

***Problem:***
```
Given an array nums of distinct integers, return all the possible permutations. You can return the answer in any order.
```



***Complexity:***
```
       Time Complexity: O(n × n!)
       Space Complexity: O(n × n!) for Result vector + O(n) recursion stack space.
```



***Code:***
```cpp
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> permute(vector<int>& nums) {
        vector<vector<int>> result;
        vector<int> current;
        vector<bool> used(nums.size(), false);
        backtrack(nums, used, current, result);
        return result;
    }

private:
    void backtrack(const vector<int>& nums, vector<bool>& used, vector<int>& current, vector<vector<int>>& result) {
        if (current.size() == nums.size()) {
            result.push_back(current);  // one valid permutation found
            return;
        }
        for (int i = 0; i < (int)nums.size(); ++i) {
            if (used[i]) continue;      // skip already used elements
            used[i] = true;
            current.push_back(nums[i]);
            backtrack(nums, used, current, result);
            current.pop_back();         // backtrack step
            used[i] = false;
        }
    }
};
```


***Testcases:***
```
Input: nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,1,2],[3,2,1]]
```

```
Input: nums = [0,1]
Output: [[0,1],[1,0]]
```

```
Input: nums = [1]
Output: [[1]]
```

## Learning card

**Pattern:** backtracking, permutations, used-array, choose-explore-unchoose

**What to focus on:** Track which elements are already used and distinguish permutations from combinations by order.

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
