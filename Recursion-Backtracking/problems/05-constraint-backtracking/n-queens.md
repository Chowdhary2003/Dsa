---
title: "N-Queens"
topic: "Constraint-based backtracking"
tags: ["backtracking", "constraint-satisfaction", "row-column-diagonals", "pruning"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# N-Queens

## Original solution notes

***Problem:***
```
The n-queens puzzle is the problem of placing n queens on an n x n chessboard such that no two queens attack each other.

Given an integer n, return all distinct solutions to the n-queens puzzle. You may return the answer in any order.

Each solution contains a distinct board configuration of the n-queens' placement, where 'Q' and '.' both indicate a queen and an empty space, respectively.
```



***Complexity:***
```
       Time Complexity: O(n!) Worst-case time
       Space Complexity:  O(n), O(n^2) for storing all boards in results
```



***Code:***
```cpp
#include <vector>
#include <string>
#include <bitset>

using namespace std;

class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> solutions;
        vector<string> board(n, string(n, '.'));
        
        // Track columns and diagonals usage
        vector<bool> cols(n, false);                    // columns occupied
        vector<bool> diag1(2 * n - 1, false);           // row + col
        vector<bool> diag2(2 * n - 1, false);           // row - col + n -1

        backtrack(0, n, board, cols, diag1, diag2, solutions);
        return solutions;
    }

private:
    void backtrack(int row, int n, vector<string>& board, 
                   vector<bool>& cols, vector<bool>& diag1, vector<bool>& diag2,
                   vector<vector<string>>& solutions) {
        if (row == n) {
            solutions.push_back(board);
            return;
        }
        for (int col = 0; col < n; ++col) {
            int d1 = row + col;
            int d2 = row - col + n - 1;
            if (cols[col] || diag1[d1] || diag2[d2]) 
                continue;

            // Place queen
            board[row][col] = 'Q';
            cols[col] = true; diag1[d1] = true; diag2[d2] = true;

            backtrack(row + 1, n, board, cols, diag1, diag2, solutions);

            // Backtrack
            board[row][col] = '.';
            cols[col] = false; diag1[d1] = false; diag2[d2] = false;
        }
    }
};
```


***Testcases:***

![Screenshot 2025-07-02 082101](https://github.com/user-attachments/assets/46dc07db-80e6-4a36-a43e-fb2d5279ad76)


```
Input: n = 1
Output: [["Q"]]
```

## Learning card

**Pattern:** backtracking, constraint-satisfaction, row-column-diagonals, pruning

**What to focus on:** Explain why one queen per row is guaranteed by the recursion and how the two diagonal indices are formed.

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
