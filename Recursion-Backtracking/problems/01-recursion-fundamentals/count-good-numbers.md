---
title: "Count Good Numbers"
topic: "Recursion fundamentals"
tags: ["math", "modular-arithmetic", "fast-exponentiation"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Count Good Numbers

## Original solution notes

***Problem:***
```
A digit string is good if the digits (0-indexed) at even indices are even and the digits at odd indices are prime (2, 3, 5, or 7).

Given an integer n, return the total number of good digit strings of length n. Since the answer may be large, return it modulo 10^9 + 7.
```



***Complexity:***
```
       Time Complexity: O(log n)
       Space Complexity: O(1)
```



***Code:***
```cpp
    static constexpr int MOD = 1e9 + 7;
    using int64 = long long;

    // Efficient modular exponentiation: (base^exp) % mod
    int64 mod_pow(int64 base, int64 exp, int mod) {
        int64 result = 1;
        base %= mod;
        while (exp > 0) {
            if (exp & 1) result = (result * base) % mod;
            base = (base * base) % mod;
            exp >>= 1;
        }
        return result;
    }

    int countGoodNumbers(long long n) {
        int64 evenCount = (n + 1) / 2;  // Even indices
        int64 oddCount = n / 2;         // Odd indices

        int64 evenWays = mod_pow(5, evenCount, MOD);
        int64 oddWays  = mod_pow(4, oddCount, MOD);

        return (evenWays * oddWays) % MOD;
    }

```


***Testcases:***
```
Input: n = 1
Output: 5
Explanation: The good numbers of length 1 are "0", "2", "4", "6", "8".

```

```
Input: n = 50
Output: 564908303

```

## Learning card

**Pattern:** math, modular-arithmetic, fast-exponentiation

**What to focus on:** Derive the number of choices at even and odd indices, then explain exponentiation by squaring and modulo handling.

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
