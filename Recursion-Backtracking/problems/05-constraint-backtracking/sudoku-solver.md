---
title: "Sudoku Solver"
topic: "Constraint-based backtracking"
tags: ["backtracking", "constraint-satisfaction", "row-column-box", "validity-check"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Sudoku Solver

## Original solution notes

***Problem:***
```
Write a program to solve a Sudoku puzzle by filling the empty cells.

A sudoku solution must satisfy all of the following rules:

1. Each of the digits 1-9 must occur exactly once in each row.
2. Each of the digits 1-9 must occur exactly once in each column.
3. Each of the digits 1-9 must occur exactly once in each of the 9 3x3 sub-boxes of the grid.

The '.' character indicates empty cells.
```



***Complexity:***
```
       Time Complexity: O(9^(N))
       Space Complexity: O(N) + O(1)
```



***Code:***
```cpp
#include <vector>
#include <array>

using namespace std;

class Solution {
public:
    void solveSudoku(vector<vector<char>>& board) {
        SudokuSolver solver(board);
        solver.solve();
    }

private:
    class SudokuSolver {
    public:
        static constexpr int N = 9;

        explicit SudokuSolver(vector<vector<char>>& b) : board(b) {
            for (int r = 0; r < N; ++r) {
                for (int c = 0; c < N; ++c) {
                    if (board[r][c] != '.') {
                        int num = board[r][c] - '0';
                        rows[r][num] = true;
                        cols[c][num] = true;
                        blocks[getBlockIndex(r, c)][num] = true;
                    }
                }
            }
        }

        bool solve() {
            for (int r = 0; r < N; ++r) {
                for (int c = 0; c < N; ++c) {
                    if (board[r][c] == '.') {
                        for (int num = 1; num <= 9; ++num) {
                            if (canPlace(r, c, num)) {
                                placeNumber(r, c, num);
                                if (solve()) return true;
                                removeNumber(r, c, num);
                            }
                        }
                        return false;  // backtrack
                    }
                }
            }
            return true;  // solved
        }

    private:
        vector<vector<char>>& board;
        array<array<bool, N + 1>, N> rows{};   // rows[r][num]
        array<array<bool, N + 1>, N> cols{};   // cols[c][num]
        array<array<bool, N + 1>, N> blocks{}; // blocks[blockIndex][num]

        static int getBlockIndex(int r, int c) {
            return (r / 3) * 3 + (c / 3);
        }

        bool canPlace(int r, int c, int num) {
            int block = getBlockIndex(r, c);
            return !rows[r][num] && !cols[c][num] && !blocks[block][num];
        }

        void placeNumber(int r, int c, int num) {
            board[r][c] = '0' + num;
            rows[r][num] = true;
            cols[c][num] = true;
            blocks[getBlockIndex(r, c)][num] = true;
        }

        void removeNumber(int r, int c, int num) {
            board[r][c] = '.';
            rows[r][num] = false;
            cols[c][num] = false;
            blocks[getBlockIndex(r, c)][num] = false;
        }
    };
};
```


***Testcases:***

![image](https://github.com/user-attachments/assets/e1d3cd3b-85b5-43f7-ba82-207ee1f4f0ca)

## Learning card

**Pattern:** backtracking, constraint-satisfaction, row-column-box, validity-check

**What to focus on:** Describe the validity constraints for a cell and how a failed branch restores the board before trying another digit.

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
