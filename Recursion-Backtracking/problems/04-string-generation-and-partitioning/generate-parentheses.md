---
title: "Generate Parentheses"
topic: "String generation & partitioning"
tags: ["backtracking", "constraint", "balanced-prefix", "pruning"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Generate Parentheses

## Original solution notes

***Problem:***
```
Given n pairs of parentheses, write a function to generate all combinations of well-formed parentheses.

```



***Complexity:***
```
       Time Complexity: O(n · 4ⁿ / √n)
       Space Complexity: O(n · 4ⁿ / √n)
```



***Code:***
```cpp
#include <iostream>
#include <vector>
#include <string>

void generateParenthesisHelper(int open, int close, int n, string current, vector<string>& result) {
    // Base case: if the current string has n open and n close parentheses, it's valid
    if (current.size() == 2 * n) {
        result.push_back(current);
        return;
    }

    // If we can still add an open parenthesis, add it
    if (open < n) {
        generateParenthesisHelper(open + 1, close, n, current + '(', result);
    }

    // If we can still add a close parenthesis, add it
    if (close < open) {
        generateParenthesisHelper(open, close + 1, n, current + ')', result);
    }
}

vector<string> generateParenthesis(int n) {
    vector<string> result;
    generateParenthesisHelper(0, 0, n, "", result);  // Start with 0 open and 0 close parentheses
    return result;
}
```


***Testcases:***
```
Input: n = 3
Output: ["((()))","(()())","(())()","()(())","()()()"]
```

```
Input: n = 1
Output: ["()"]
```

## Learning card

**Pattern:** backtracking, constraint, balanced-prefix, pruning

**What to focus on:** Explain the open/close counters and why a closing bracket can never outnumber opened brackets in a prefix.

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
