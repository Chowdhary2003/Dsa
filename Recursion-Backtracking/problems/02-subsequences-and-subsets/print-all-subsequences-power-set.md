---
title: "Print all subsequences or Power Set"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "subsequence", "power-set"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Print all subsequences or Power Set

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Generate the power set of the input array, including the empty subset. The implementation builds subsets iteratively by appending each value to the subsets already produced.

## C++ Implementation

```cpp
/*

Time Complexity: O(2^n) 
Space Complexity: O(2^n * n)

*/
vector<vector<int>> subsets(vector<int>& nums) {
    vector<vector<int>> result = {{}}; // Add the empty subset
    for (int num : nums) {
        int size = result.size();
        for (int i = 0; i < size; i++) {
            vector<int> subset = result[i];
            subset.push_back(num);
            result.push_back(subset);
        }
    }
    return result;
}
```

## Learning card

**Pattern:** recursion, include-exclude, subsequence, power-set

**What to focus on:** Draw the include/exclude recursion tree and explain why n positions create 2^n leaves.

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
