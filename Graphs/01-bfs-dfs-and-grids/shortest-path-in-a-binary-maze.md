# Shortest Path in a Binary Maze

> **Pattern:** BFS · 4-directional grid shortest path  
> **Section:** [BFS, DFS & Grid Traversal](../01-bfs-dfs-and-grids/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Run BFS from the supplied source cell and expand through valid open cells. In an unweighted maze, the first distance assigned to a cell is optimal.

## Complexity

```text
Time: O(m × n).
Auxiliary space: O(m × n) for BFS distance/visited state and queue.
```

## C++ implementation

```cpp
#include <vector>

#include <queue>

#include <climits>

using namespace std;

class Solution {

public:

    int shortestPathBinaryMatrix(vector<vector<int>>& grid, int srcRow, int srcCol, int destRow, int destCol) {

        int n = grid.size();

        int m = grid[0].size();

        // Check if source or destination cell is blocked

        if (grid[srcRow][srcCol] == 0 || grid[destRow][destCol] == 0) {

            return -1;

        }

        // Array to store the shortest distance from source to each cell

        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));

        // Queue for BFS traversal

        queue<pair<int, int>> q;

        // Starting from the source cell

        q.push({srcRow, srcCol});

        dist[srcRow][srcCol] = 0;

        // Possible movements in 8 directions (horizontal, vertical, diagonal)

        vector<int> dr = {-1, -1, -1, 0, 0, 1, 1, 1};

        vector<int> dc = {-1, 0, 1, -1, 1, -1, 0, 1};

        // Perform BFS traversal

        while (!q.empty()) {

            int currRow = q.front().first;

            int currCol = q.front().second;

            q.pop();

            // If the destination cell is reached, return the shortest distance

            if (currRow == destRow && currCol == destCol) {

                return dist[currRow][currCol];

            }

            // Explore the neighbors of the current cell

            for (int i = 0; i < 8; i++) {

                int newRow = currRow + dr[i];

                int newCol = currCol + dc[i];

                // Check if the neighbor is within the grid boundaries

                if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m && grid[newRow][newCol] == 1) {

                    // Update the distance if a shorter path is found

                    if (dist[currRow][currCol] + 1 < dist[newRow][newCol]) {

                        dist[newRow][newCol] = dist[currRow][currCol] + 1;

                        q.push({newRow, newCol});

                    }

                }

            }

        }

        // If the destination cell is not reachable

        return -1;

    }

};
```

## Pitfalls and edge cases

- The source snippet uses a method name similar to Binary Matrix but accepts arbitrary source and destination coordinates. Check row/column bounds and whether source/destination cells are traversable.

## Active-recall questions

- [ ] What is the difference from Binary Matrix?
- [ ] Why can visited be encoded by a distance value?
- [ ] How does the allowed direction set change the result?

## Related notes

- [Shortest Path in Binary Matrix](../01-bfs-dfs-and-grids/shortest-path-in-binary-matrix.md)
- [BFS Traversal](../00-foundations/bfs-traversal.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
