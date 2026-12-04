# Counting Islands with 8-Directional Connectivity

> **Pattern:** Grid BFS · connected components · 8 neighbors  
> **Section:** [BFS, DFS & Grid Traversal](../01-bfs-dfs-and-grids/README.md)  
> **Source note:** Original file title: No.of distinct islands.md; implementation counts 8-direction connected components, not distinct shapes.  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

The implementation counts connected land components, treating horizontal, vertical, and diagonal neighbors as connected. It uses BFS with an eight-direction neighborhood.

## Complexity

```text
Time: O(m × n) to visit the grid.
Auxiliary space: O(m × n) in the worst case for traversal and stored shapes.
```

## C++ implementation

```cpp
class Solution {
private:
    void bfs(int row, int col, vector<vector<int>>& vis, vector<vector<char>>& grid) {
        // Mark the current cell as visited
        vis[row][col] = 1;
        queue<pair<int, int>> q;
        q.push({row, col}); // Push the current cell into the queue
        int n = grid.size();
        int m = grid[0].size();

        // While the queue is not empty, perform BFS
        while (!q.empty()) {
            int row = q.front().first;
            int col = q.front().second;
            q.pop();

            // Traverse in all four directions
            for (int delrow = -1; delrow <= 1; delrow++) {
                for (int delcol = -1; delcol <= 1; delcol++) {
                    int nrow = row + delrow;
                    int ncol = col + delcol;

                    // Check if the neighbor cell is valid and unvisited land
                    if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && grid[nrow][ncol] == '1' && !vis[nrow][ncol]) {
                        vis[nrow][ncol] = 1;
                        q.push({nrow, ncol}); // Push the neighbor cell into the queue
                    }
                }
            }
        }
    }

public:
    // Function to find the number of islands.
    int numIslands(vector<vector<char>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        // Create a visited array and initialize it to 0
        vector<vector<int>> vis(n, vector<int>(m, 0));

        int cnt = 0; // Counter for the number of islands

        // Traverse the grid
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < m; col++) {
                // If the cell is unvisited land, increment the counter and perform BFS
                if (!vis[row][col] && grid[row][col] == '1') {
                    cnt++;
                    bfs(row, col, vis, grid); // Perform BFS from the current land cell
                }
            }
        }

        return cnt; // Return the number of islands
    }
};
```

## Pitfalls and edge cases

- Despite the original filename, this code does not count distinct island shapes: it never records or normalizes a component’s shape. Diagonal contact also joins two land cells here, unlike four-direction island problems.

## Active-recall questions

- [ ] Which eight neighboring positions are considered?
- [ ] Would diagonal-only contact join two cells?
- [ ] What additional representation is needed to count distinct island shapes?

## Related notes

- [Number of Islands](../01-bfs-dfs-and-grids/number-of-islands.md)
- [Number of Enclaves](../01-bfs-dfs-and-grids/number-of-enclaves.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
