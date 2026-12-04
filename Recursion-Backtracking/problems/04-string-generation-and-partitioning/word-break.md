---
title: "Word Break"
topic: "String generation & partitioning"
tags: ["recursion", "string-partitioning", "prefix-search", "memoization-opportunity"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Word Break

## Original solution notes


***Problem:***
```
Given a string s and a dictionary of strings wordDict, return true if s can be segmented into a space-separated sequence of one or more dictionary words.

Note that the same word in the dictionary may be reused multiple times in the segmentation.
```



***Complexity:***
```
       Time Complexity: O(N² * M)
       Space Complexity: O(N + M * K)
```



***Code:***
```cpp
#include <string>
#include <unordered_set>
#include <vector>

using namespace std;

class Solution {
public:
    bool wordBreak(const string& s, const vector<string>& wordDict) {
        unordered_set<string> dict(wordDict.begin(), wordDict.end());

        // dp[i] means s[0..i-1] can be segmented
        vector<bool> dp(s.length() + 1, false);
        dp[0] = true;  // empty string can be segmented trivially

        for (size_t i = 1; i <= s.length(); ++i) {
            for (size_t j = 0; j < i; ++j) {
                if (dp[j] && dict.count(s.substr(j, i - j))) {
                    dp[i] = true;
                    break;  // Found a valid segmentation, no need to check more partitions
                }
            }
        }
        return dp[s.length()];
    }
};
```


***Testcases:***
```
Input: s = "leetcode", wordDict = ["leet","code"]
Output: true
Explanation: Return true because "leetcode" can be segmented as "leet code".
```


```
Input: s = "applepenapple", wordDict = ["apple","pen"]
Output: true
Explanation: Return true because "applepenapple" can be segmented as "apple pen apple".
Note that you are allowed to reuse a dictionary word.
```


```
Input: s = "catsandog", wordDict = ["cats","dog","sand","and","cat"]
Output: false
```

## Learning card

**Pattern:** recursion, string-partitioning, prefix-search, memoization-opportunity

**What to focus on:** Define the suffix/prefix state and identify overlapping subproblems that could motivate memoization.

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
