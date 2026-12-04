// Problem: Cherry Pickup II
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/cherry-pickup-ii.md.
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
#include <algorithm>
#include <numeric>

using namespace std;

class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int rows = (int)grid.size();
        int cols = (int)grid[0].size();

        // 3D DP cache: dp[row][col1][col2]
        // Stores max cherries collected starting from this state
        vector<vector<vector<int>>> dp(rows,
            vector<vector<int>>(cols, vector<int>(cols, -1)));

        return dfs(grid, 0, 0, cols - 1, dp);
    }

private:
    int dfs(const vector<vector<int>>& grid, int row, int col1, int col2,
            vector<vector<vector<int>>>& dp) {
        int rows = (int)grid.size();
        int cols = (int)grid[0].size();

        // Boundary check
        if (col1 < 0 || col1 >= cols || col2 < 0 || col2 >= cols)
            return INT_MIN; // invalid path

        // Base case: last row
        if (row == rows - 1) {
            if (col1 == col2) return grid[row][col1];
            else return grid[row][col1] + grid[row][col2];
        }

        if (dp[row][col1][col2] != -1) return dp[row][col1][col2];

        // Current cherries collected
        int cherries = (col1 == col2) ? grid[row][col1] : grid[row][col1] + grid[row][col2];

        int max_cherries = INT_MIN;

        // Try all moves for both robots (3x3 = 9)
        for (int new_col1 = col1 - 1; new_col1 <= col1 + 1; ++new_col1) {
            for (int new_col2 = col2 - 1; new_col2 <= col2 + 1; ++new_col2) {
                int temp = dfs(grid, row + 1, new_col1, new_col2, dp);
                max_cherries = max(max_cherries, temp);
            }
        }

        dp[row][col1][col2] = cherries + max_cherries;
        return dp[row][col1][col2];
    }
};
