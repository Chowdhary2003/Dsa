---
title: "Combination Sum"
topic: "Combinations & permutations"
tags: ["backtracking", "combinations", "unlimited-reuse", "pruning"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Combination Sum

## Original solution notes

***Problem:***
```
Given an array of distinct integers candidates and a target integer target, return a list of all unique combinations of candidates where the chosen numbers sum to target. You may return the combinations in any order.

The same number may be chosen from candidates an unlimited number of times. Two combinations are unique if the frequency of at least one of the chosen numbers is different.
```



***Complexity:***
```
       Time Complexity: O(N^(T/min))
       Space Complexity: O(T/min)
```



***Code:***
```cpp
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
        vector<vector<int>> result;
        vector<int> combination;
        sort(candidates.begin(), candidates.end()); // sort for pruning
        backtrack(candidates, target, 0, combination, result);
        return result;
    }

private:
    void backtrack(const vector<int>& candidates, int target, size_t start,
                   vector<int>& combination, vector<vector<int>>& result) {
        if (target == 0) {
            result.push_back(combination); // Found valid combination
            return;
        }
        
        for (size_t i = start; i < (int)candidates.size(); ++i) {
            if (candidates[i] > target) break; // prune early
            combination.push_back(candidates[i]);
            // Not i+1 because we can reuse same element
            backtrack(candidates, target - candidates[i], i, combination, result);
            combination.pop_back(); // Backtrack
        }
    }
};
```


***Testcases:***
```
Input: candidates = [2,3,6,7], target = 7
Output: [[2,2,3],[7]]
Explanation:
2 and 3 are candidates, and 2 + 2 + 3 = 7. Note that 2 can be used multiple times.
7 is a candidate, and 7 = 7.
These are the only two combinations.
```

```
Input: candidates = [2,3,5], target = 8
Output: [[2,2,2,2],[2,3,3],[3,5]]
```

```
Input: candidates = [2], target = 1
Output: []
```

## Learning card

**Pattern:** backtracking, combinations, unlimited-reuse, pruning

**What to focus on:** Contrast i with i + 1 in the recursive call: this problem permits reuse of the current candidate.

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
