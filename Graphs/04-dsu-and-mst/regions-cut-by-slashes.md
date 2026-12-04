# Regions Cut by Slashes

> **Pattern:** DSU · cell subdivision · planar regions  
> **Section:** [Disjoint Set Union & Spanning Trees](../04-dsu-and-mst/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

An n x n grid is composed of 1 x 1 squares where each 1 x 1 square consists of a '/', '\', or blank space ' '. These characters divide the square into contiguous regions.

Given the grid grid represented as a string array, return the number of regions.

Note that backslash characters are escaped, so a '\' is represented as '\\'.

## Core idea

Split each grid cell into four triangular parts. Union the parts that are connected inside a cell and union neighboring cell parts across shared borders; the remaining DSU components are regions.

## Complexity

```text
Time Complexity: O(N² * α(N²))
       Space Complexity: O(N²)
```

## C++ implementation

```cpp
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    int regionsBySlashes(const vector<string>& grid) {
        int n = grid.size();
        int size = n * n * 4;  // 4 parts per cell
        vector<int> parent(size);

        // Initialize Union-Find structure
        for (int i = 0; i < size; ++i) {
            parent[i] = i;
        }

        // Helper to find root of a component
        auto find = [&](int x) {
            while (x != parent[x]) {
                parent[x] = parent[parent[x]]; // path compression
                x = parent[x];
            }
            return x;
        };

        // Helper to union two components
        auto unite = [&](int x, int y) {
            int px = find(x);
            int py = find(y);
            if (px != py) parent[px] = py;
        };

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int base = (i * n + j) * 4;
                char c = grid[i][j];

                // Internal connections
                if (c == ' ') {
                    // All parts connected
                    unite(base + 0, base + 1);
                    unite(base + 1, base + 2);
                    unite(base + 2, base + 3);
                } else if (c == '/') {
                    unite(base + 0, base + 3);
                    unite(base + 1, base + 2);
                } else if (c == '\\') {
                    unite(base + 0, base + 1);
                    unite(base + 2, base + 3);
                }

                // External connections with neighbors
                // Connect bottom of current to top of cell below
                if (i + 1 < n) {
                    int bottom = base + 2;
                    int top = ((i + 1) * n + j) * 4 + 0;
                    unite(bottom, top);
                }
                // Connect right of current to left of right cell
                if (j + 1 < n) {
                    int right = base + 1;
                    int left = (i * n + (j + 1)) * 4 + 3;
                    unite(right, left);
                }
            }
        }

        // Count number of distinct roots
        int regions = 0;
        for (int i = 0; i < size; ++i) {
            if (find(i) == i) ++regions;
        }
        return regions;
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/21e74e5c-5996-4065-a1cd-a83f9f6b096d" width="500" />


<img src="https://github.com/user-attachments/assets/d6e53e28-49c4-4e05-8430-41c01466b8b1" width="500" />

## Pitfalls and edge cases

- Be consistent about triangle numbering and cell offsets. Blank cells connect all four parts; slash and backslash connect different pairs.

## Active-recall questions

- [ ] Why subdivide each cell into four parts?
- [ ] Which triangle pairs connect for `/` and `\`?
- [ ] Why does the DSU component count equal the region count?

## Related notes

- [Redundant Connection](../04-dsu-and-mst/redundant-connection.md)
- [Number of Islands](../01-bfs-dfs-and-grids/number-of-islands.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
