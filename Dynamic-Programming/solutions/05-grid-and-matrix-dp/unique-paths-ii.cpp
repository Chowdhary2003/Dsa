// Problem: Unique Paths II
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/unique-paths-ii.md.
// This is a judge-style snippet: add a main() or platform wrapper when running locally.

#include <algorithm>
#include <array>
#include <cmath>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

#include <vector>
using namespace std;

int uniquePathsWithObstacles(vector<vector<int>>& grid) {
    int m = grid.size();
    int n = grid[0].size();
    
    // DP array to store the number of ways to reach each cell
    vector<vector<int>> dp(m, vector<int>(n, 0));

    // Start point (if no obstacle)
    if (grid[0][0] == 0) {
        dp[0][0] = 1;
    }

    // Fill the first row (can only come from the left)
    for (int j = 1; j < n; ++j) {
        if (grid[0][j] == 0) {
            dp[0][j] = dp[0][j - 1];
        }
    }

    // Fill the first column (can only come from above)
    for (int i = 1; i < m; ++i) {
        if (grid[i][0] == 0) {
            dp[i][0] = dp[i - 1][0];
        }
    }

    // Fill the rest of the grid
    for (int i = 1; i < m; ++i) {
        for (int j = 1; j < n; ++j) {
            if (grid[i][j] == 0) {
                dp[i][j] = dp[i - 1][j] + dp[i][j - 1];
            }
        }
    }

    return dp[m - 1][n - 1];
}
