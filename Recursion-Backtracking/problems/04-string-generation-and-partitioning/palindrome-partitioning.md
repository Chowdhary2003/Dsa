---
title: "Palindrome Partitioning"
topic: "String generation & partitioning"
tags: ["backtracking", "string-partitioning", "precomputation", "dynamic-programming-table"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Palindrome Partitioning

## Original solution notes

***Problem:***
```
Given a string s, partition s such that every substring of the partition is a palindrome. Return all possible palindrome partitioning of s.
```



***Complexity:***
```
       Time Complexity: O(n * 2ⁿ)
       Space Complexity: O(n * 2ⁿ)
```



***Code:***
```cpp
#include <vector>
#include <string>
#include <functional>

using namespace std;

class Solution {
public:
    vector<vector<string>> partition(string s) {
        int n = s.size();
        vector<vector<string>> result;
        vector<string> current;

        // Precompute palindrome table (optional but improves performance)
        vector<vector<bool>> isPalindrome(n, vector<bool>(n, false));
        for (int len = 1; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                if (s[i] == s[j] && (len <= 2 || isPalindrome[i+1][j-1])) {
                    isPalindrome[i][j] = true;
                }
            }
        }

        auto backtrack = [&](int start, const auto& backtrack_ref) -> void {
            if (start == n) {
                result.push_back(current);
                return;
            }
            for (int end = start; end < n; ++end) {
                if (isPalindrome[start][end]) {
                    current.push_back(s.substr(start, end - start + 1));
                    backtrack_ref(end + 1, backtrack_ref);
                    current.pop_back(); // backtrack
                }
            }
        };

        backtrack(0, backtrack);
        return result;
    }
};
```


***Testcases:***
```
Input: s = "aab"
Output: [["a","a","b"],["aa","b"]]
```

```
Input: s = "a"
Output: [["a"]]
```

## Learning card

**Pattern:** backtracking, string-partitioning, precomputation, dynamic-programming-table

**What to focus on:** Explain the start index, palindrome test, and why precomputing palindrome intervals reduces repeated checks.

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
