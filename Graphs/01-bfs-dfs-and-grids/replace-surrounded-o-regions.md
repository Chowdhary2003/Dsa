# Replace Surrounded O Regions

> **Pattern:** Boundary flood fill · capture regions  
> **Section:** [BFS, DFS & Grid Traversal](../01-bfs-dfs-and-grids/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Preserve every `O` connected to a boundary `O`; convert the remaining `O` cells to `X`. The boundary-connected cells cannot be fully surrounded.

## Complexity

```text
Time: O(m × n).
Auxiliary space: O(m × n) worst case for recursive traversal.
```

## C++ implementation

```cpp
class Solution {

public:

    // Helper function for flood fill

    void floodFill(vector<vector<char>>& screen, int x, int y, char targetC, char newC) {

        // Base cases: Out of bounds or not the target color

        if (x < 0 || x >= screen.size() || y < 0 || y >= screen[0].size() || screen[x][y] != targetC)

            return;

        

        // Change the current cell to the new color

        screen[x][y] = newC;

        

        // Recursive calls for adjacent cells

        floodFill(screen, x + 1, y, targetC, newC);

        floodFill(screen, x - 1, y, targetC, newC);

        floodFill(screen, x, y + 1, targetC, newC);

        floodFill(screen, x, y - 1, targetC, newC);

    }

    

    vector<vector<char>> fill(int n, int m, vector<vector<char>>& mat) {

        // Perform flood fill for boundary cells

        for (int i = 0; i < n; ++i) {

            for (int j = 0; j < m; ++j) {

                // If a boundary cell is 'O', start flood fill

                if ((i == 0 || i == n - 1 || j == 0 || j == m - 1) && mat[i][j] == 'O') {

                    floodFill(mat, i, j, 'O', '-'); // Replace 'O' with '-' as temporary marker

                }

            }

        }

        

        // Finalize the filled regions

        for (int i = 0; i < n; ++i) {

            for (int j = 0; j < m; ++j) {

                if (mat[i][j] == 'O') {

                    mat[i][j] = 'X'; // Remaining 'O' cells are changed to 'X'

                } else if (mat[i][j] == '-') {

                    mat[i][j] = 'O'; // Revert temporary markers '-' back to 'O'

                }

            }

        }

        

        return mat;

    }

};
```

## Pitfalls and edge cases

- Use a temporary marker that cannot be confused with the input symbols. Check single-row and single-column boards.

## Active-recall questions

- [ ] Why are boundary-connected O cells safe?
- [ ] What does the temporary marker represent?
- [ ] Why is this approach simpler than testing every region?

## Related notes

- [Surrounded Regions](../01-bfs-dfs-and-grids/surrounded-regions.md)
- [Number of Enclaves](../01-bfs-dfs-and-grids/number-of-enclaves.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
