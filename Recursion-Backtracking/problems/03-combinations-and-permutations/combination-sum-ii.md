---
title: "Combination Sum II"
topic: "Combinations & permutations"
tags: ["backtracking", "combinations", "duplicate-skipping", "sorting", "single-use-elements"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Combination Sum II

## Original solution notes

***Problem:***
```
Given a collection of candidate numbers (candidates) and a target number (target), find all unique combinations in candidates where the candidate numbers sum to target.

Each number in candidates may only be used once in the combination.

Note: The solution set must not contain duplicate combinations.
```



***Complexity:***
```
       Time Complexity: O(2^n), Sorting O(n log n)
       Space Complexity: O(n), O(k) for result
```



***Code:***
```cpp
#include <vector>
#include <algorithm>

class Solution {
public:
    std::vector<std::vector<int>> combinationSum2(std::vector<int>& candidates, int target) {
        std::vector<std::vector<int>> results;
        std::vector<int> combination;
        std::sort(candidates.begin(), candidates.end()); // Sort to handle duplicates and pruning
        backtrack(candidates, target, 0, combination, results);
        return results;
    }
    
private:
    void backtrack(const std::vector<int>& candidates, int target, int start,
                   std::vector<int>& combination, std::vector<std::vector<int>>& results) {
        if (target == 0) {
            results.push_back(combination);  // found valid combination
            return;
        }

        for (int i = start; i < (int)candidates.size(); ++i) {
            // Skip duplicates at the same recursive depth
            if (i > start && candidates[i] == candidates[i - 1]) continue;

            if (candidates[i] > target) break;  // no need to continue, candidates sorted
            
            combination.push_back(candidates[i]);
            backtrack(candidates, target - candidates[i], i + 1, combination, results); // i+1 to avoid reuse
            combination.pop_back();
        }
    }
};
```


***Testcases:***
```
Input: candidates = [10,1,2,7,6,1,5], target = 8
Output: 
[
[1,1,6],
[1,2,5],
[1,7],
[2,6]
]
```

```
Input: candidates = [2,5,2,1,2], target = 5
Output: 
[
[1,2,2],
[5]
]
```

## Learning card

**Pattern:** backtracking, combinations, duplicate-skipping, sorting, single-use-elements

**What to focus on:** Explain why equal values are skipped only at the same recursion depth, and why the next call starts at i + 1.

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
