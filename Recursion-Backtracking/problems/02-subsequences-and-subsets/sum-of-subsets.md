---
title: "Sum of subsets"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "subset-sum", "enumeration"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Sum of subsets

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Calculate the sum of every subset of the input array, including the empty subset, then return the sums in increasing order.

## C++ Implementation

```cpp
vector<int> subsetSum(vector<int> &num) {

    int n = num.size();

    vector<int> ans;

    // Generate subsets using bitmasking

    for (int i = 0; i < (1 << n); i++) {

        int sum = 0;

        for (int j = 0; j < n; j++) {

            if ((i >> j) & 1) {  // Check if jth bit is set

                sum += num[j];

            }

        }

        ans.push_back(sum);

    }

    // Sort the vector in increasing order

    sort(ans.begin(), ans.end());

    return ans;

}

```

## Learning card

**Pattern:** recursion, include-exclude, subset-sum, enumeration

**What to focus on:** Write the state in terms of index and current sum, then identify the exact output condition.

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
