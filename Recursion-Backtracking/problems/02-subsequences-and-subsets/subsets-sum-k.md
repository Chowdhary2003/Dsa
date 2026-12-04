---
title: "Return Subsets Sum to K"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "subsets", "target-sum"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Return Subsets Sum to K

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Generate subsets of the input array whose selected elements add up to K. The implementation explores include/exclude choices recursively and stores matching selections.

## C++ Implementation

```cpp
void findSubsets(vector<int>& arr, int index, int target, vector<int>& current, vector<vector<int>>& result) {
    if (target == 0) {
        result.push_back(current);
        return;
    }
    if (index >= arr.size() || target < 0) {
        return;
    }
    current.push_back(arr[index]);
    findSubsets(arr, index + 1, target - arr[index], current, result);
    current.pop_back();
    findSubsets(arr, index + 1, target, current, result);
}

vector<vector<int>> findSubsetsThatSumToK(vector<int>& arr, int k) {
    vector<vector<int>> result;
    vector<int> current;
    sort(arr.begin(), arr.end()); // Sort the array for unique subsets
    findSubsets(arr, 0, k, current, result);
    return result;
}
```

## Learning card

**Pattern:** recursion, include-exclude, subsets, target-sum

**What to focus on:** Clarify whether the required output is one subset, a count, or all subsets; that changes the stopping and aggregation logic.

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
