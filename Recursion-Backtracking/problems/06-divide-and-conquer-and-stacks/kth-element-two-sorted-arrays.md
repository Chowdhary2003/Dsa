---
title: "Find element in two merged arrays"
topic: "Divide & conquer, sorting & stacks"
tags: ["binary-search", "partitioning", "two-sorted-arrays", "kth-element"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Find element in two merged arrays

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Return the k-th element in the combined ordering of two sorted arrays without explicitly merging them. The function returns -1 when k is outside the valid range.

## C++ Implementation

```cpp
int findKthElement(vector<int> arr1, vector<int> arr2, int k) {
    int m = arr1.size();
    int n = arr2.size();

    if (k < 1 || k > m + n) {
        // Handle out-of-bounds k.
        return -1;
    }

    int st1 = 0, st2 = 0;

    while (true) {
        if (st1 == m) {
            return arr2[st2 + k - 1];
        }
        if (st2 == n) {
            return arr1[st1 + k - 1];
        }
        if (k == 1) {
            return min(arr1[st1], arr2[st2]);
        }

        int mid1 = min(st1 + k / 2 - 1, m - 1);
        int mid2 = min(st2 + k / 2 - 1, n - 1);

        if (arr1[mid1] <= arr2[mid2]) {
            k -= mid1 - st1 + 1;
            st1 = mid1 + 1;
        } else {
            k -= mid2 - st2 + 1;
            st2 = mid2 + 1;
        }
    }
}
```

## Learning card

**Pattern:** binary-search, partitioning, two-sorted-arrays, kth-element

**What to focus on:** Define the left-part size and the cross-array partition conditions; test boundary sentinels when one side is empty.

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
