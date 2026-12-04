// Problem: Minimum Path Sum
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/minimum-path-sum.md.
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
#include <iostream>

using std::vector;
using std::min;

class Solution {
public:
    int minPathSum(const vector<vector<int>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;

        int m = (int)grid.size();
        int n = (int)grid[0].size();

        // Using a single vector for DP to optimize space
        vector<int> dp(n, 0);

        // Initialize dp[0] for the first row
        dp[0] = grid[0][0];

        // Initialize first row (only right moves possible)
        for (int j = 1; j < n; ++j) {
            dp[j] = dp[j - 1] + grid[0][j];
        }

        // Fill dp for the rest of the grid row by row
        for (int i = 1; i < m; ++i) {
            // Update the first column of the current row (only down moves)
            dp[0] += grid[i][0];
            for (int j = 1; j < n; ++j) {
                // Take min of coming from top (dp[j]) or left (dp[j-1])
                dp[j] = grid[i][j] + min(dp[j], dp[j - 1]);
            }
        }

        return dp[n - 1];
    }
};
