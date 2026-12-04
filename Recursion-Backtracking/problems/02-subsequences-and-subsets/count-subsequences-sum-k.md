---
title: "Count all subsequences with sum K"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "subsequence", "counting"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Count all subsequences with sum K

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Count the subsets of the input array whose elements sum to the requested value. The provided implementation uses memoized recursion and returns the count modulo 1,000,000,007.

## C++ Implementation

```cpp
/*

Time Complexity: O(N * sum) 
Space Complexity: O(N * sum)

*/
int mod = (int)(1e9 + 7); // Initialize mod value for calculations
vector<vector<int>> dp; // 2D vector to store dynamic programming values
int N; // Size of the array

int fun(int pos, int sum, int arr[]) {
    if (pos >= N)
        return sum == 0; // Check if sum is zero when array position reaches end

    int &ans = dp[pos][sum]; // Reference to store calculated value in dp vector
    if (ans != -1)
        return ans; // Return the already calculated value from dp vector

    ans = 0; // Initialize answer with zero

    ans += fun(pos + 1, sum, arr); // Recursively call function for next position with sum unchanged
    ans %= mod; // Take modulo of the answer to avoid overflow
    if (arr[pos] <= sum)
        ans += fun(pos + 1, sum - arr[pos], arr), ans %= mod; // Recursively call function for next position with reduced sum

    return ans; // Return the calculated answer
}

int perfectSum(int arr[], int n, int sum) {
    dp.assign(n + 1, vector<int>(sum + 1, -1)); // Initialize dp vector with -1
    N = n; // Assign n to N variable
    
    return fun(0, sum, arr); // Call recursive function with initial parameters
}
```

## Learning card

**Pattern:** recursion, include-exclude, subsequence, counting

**What to focus on:** Derive why the two recursive branches add their counts and what the base case returns.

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
