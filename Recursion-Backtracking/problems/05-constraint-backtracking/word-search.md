---
title: "Word Search"
topic: "Constraint-based backtracking"
tags: ["backtracking", "grid-dfs", "visited-state", "path-tracking"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Word Search

## Original solution notes

***Problem:***
```
Given an m x n grid of characters board and a string word, return true if word exists in the grid.

The word can be constructed from letters of sequentially adjacent cells, where adjacent cells are horizontally or vertically neighboring. The same letter cell may not be used more than once.
```



***Complexity:***
```
       Time Complexity: O(m * n * 4^k), where k = word.length()
       Space Complexity: O(k)
```



***Code:***
```cpp
#include <vector>
#include <string>

using namespace std;

class Solution {
public:
    bool exist(vector<vector<char>>& board, const string& word) {
        int m = board.size();
        if (m == 0) return false;
        int n = board[0].size();

        // Lambda for DFS with backtracking
        function<bool(int, int, int)> dfs = [&](int row, int col, int idx) -> bool {
            // If all chars matched
            if (idx == (int)word.size()) return true;

            // Boundary and character checks
            if (row < 0 || row >= m || col < 0 || col >= n || board[row][col] != word[idx]) 
                return false;

            // Mark cell as visited by temporarily changing char
            char temp = board[row][col];
            board[row][col] = '#';  // any sentinel char that won't match word chars

            // Explore neighbors
            bool found = dfs(row + 1, col, idx + 1) ||
                         dfs(row - 1, col, idx + 1) ||
                         dfs(row, col + 1, idx + 1) ||
                         dfs(row, col - 1, idx + 1);

            // Backtrack
            board[row][col] = temp;

            return found;
        };

        // Try DFS from every cell matching word[0]
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (board[i][j] == word[0]) {
                    if (dfs(i, j, 0)) return true;
                }
            }
        }
        return false;
    }
};
```


***Testcases:***

<img width="945" height="719" alt="Screenshot 2025-07-11 090302" src="https://github.com/user-attachments/assets/60b0be47-b9f3-4b52-b4c4-b8ae41dc5dd7" />

<img width="945" height="713" alt="Screenshot 2025-07-11 090312" src="https://github.com/user-attachments/assets/260180b3-9ac6-4dda-a591-4d9fec26ab51" />

<img width="931" height="731" alt="Screenshot 2025-07-11 090320" src="https://github.com/user-attachments/assets/dfb22548-9a78-4a08-a5e3-f42227502164" />

## Learning card

**Pattern:** backtracking, grid-dfs, visited-state, path-tracking

**What to focus on:** Explain why the visited mark is local to the current path and must be undone when a branch fails.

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
