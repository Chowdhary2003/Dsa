# Path With Minimum Effort

> **Pattern:** Minimax path · Dijkstra-style relaxation  
> **Section:** [Shortest-Path Algorithms](../03-shortest-paths/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are a hiker preparing for an upcoming hike. You are given heights, a 2D array of size rows x columns, where heights[row][col] represents the height of cell (row, col). You are situated in the top-left cell, (0, 0), and you hope to travel to the bottom-right cell, (rows-1, columns-1) (i.e., 0-indexed). You can move up, down, left, or right, and you wish to find a route that requires the minimum effort.

A route's effort is the maximum absolute difference in heights between two consecutive cells of the route.

Return the minimum effort required to travel from the top-left cell to the bottom-right cell.

## Core idea

The cost of a path is its maximum absolute height difference along any edge. Dijkstra’s relaxation is `candidate = max(currentEffort, edgeEffort)`, and the goal is to minimize this bottleneck value.

## Complexity

```text
Time Complexity: O(M * N * log(M*N))
       Space Complexity: O(M * N)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <cmath>
#include <limits>

using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();

        // Directions: up, down, left, right
        vector<pair<int, int>> directions = {{0,1}, {1,0}, {0,-1}, {-1,0}};
        vector<vector<int>> effort(rows, vector<int>(cols, numeric_limits<int>::max()));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> minHeap;

        effort[0][0] = 0;
        minHeap.emplace(0, 0, 0); // {effort, row, col}

        while (!minHeap.empty()) {
            auto [curEffort, row, col] = minHeap.top();
            minHeap.pop();

            if (row == rows - 1 && col == cols - 1)
                return curEffort;

            for (auto [dr, dc] : directions) {
                int nr = row + dr;
                int nc = col + dc;

                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int nextEffort = max(curEffort, abs(heights[nr][nc] - heights[row][col]));
                    if (nextEffort < effort[nr][nc]) {
                        effort[nr][nc] = nextEffort;
                        minHeap.emplace(nextEffort, nr, nc);
                    }
                }
            }
        }

        return 0; // Should never reach here
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 150105](https://github.com/user-attachments/assets/16951774-75a3-4d4f-910e-c3527f98a826)


![Screenshot 2025-05-20 150115](https://github.com/user-attachments/assets/37c92052-28c6-40ee-8871-73409197544f)

## Pitfalls and edge cases

- This is not the sum of edge weights. Use the maximum operation when extending a path; guard empty input if the platform does not guarantee a non-empty grid.

## Active-recall questions

- [ ] What is the path cost definition?
- [ ] Why does relaxation use `max`?
- [ ] How is this different from ordinary shortest path?

## Related notes

- [Swim in Rising Water](../03-shortest-paths/swim-in-rising-water.md)
- [Dijkstra’s Algorithm](../03-shortest-paths/dijkstras-algorithm.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
