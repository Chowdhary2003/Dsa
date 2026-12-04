// Problem: Cherry Pickup
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/cherry-pickup.md.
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
#include <limits>

using namespace std;

class Solution {
public:
    int cherryPickup(vector<vector<int>>& grid) {
        int n = (int)grid.size();
        // dp[r1][c1][r2] stores max cherries when person A at (r1, c1), person B at (r2, c2)
        // where c2 = r1 + c1 - r2 (total steps t = r1 + c1 = r2 + c2)
        vector<vector<vector<int>>> dp(n, vector<vector<int>>(n, vector<int>(n, numeric_limits<int>::min())));
        
        dp[0][0][0] = grid[0][0];

        for (int t = 1; t <= 2 * (n - 1); ++t) {
            vector<vector<vector<int>>> dpNew(n, vector<vector<int>>(n, vector<int>(n, numeric_limits<int>::min())));
            for (int r1 = max(0, t - (n - 1)); r1 <= min(n - 1, t); ++r1) {
                int c1 = t - r1;
                if (c1 >= n) continue;
                for (int r2 = max(0, t - (n - 1)); r2 <= min(n - 1, t); ++r2) {
                    int c2 = t - r2;
                    if (c2 >= n) continue;
                    // Blocked cell check
                    if (grid[r1][c1] == -1 || grid[r2][c2] == -1) continue;

                    int cherries = grid[r1][c1];
                    if (r1 != r2 || c1 != c2) cherries += grid[r2][c2];

                    // Check 4 possible previous states
                    int bestPrev = numeric_limits<int>::min();
                    for (int pr1 = r1 - 1; pr1 <= r1; ++pr1) {
                        for (int pr2 = r2 - 1; pr2 <= r2; ++pr2) {
                            int pc1 = t - 1 - pr1;
                            int pc2 = t - 1 - pr2;

                            if (pr1 >= 0 && pr2 >= 0 && pc1 >= 0 && pc2 >= 0 &&
                                pr1 < n && pr2 < n && pc1 < n && pc2 < n) {
                                if (dp[pr1][pc1][pr2] != numeric_limits<int>::min()) {
                                    bestPrev = max(bestPrev, dp[pr1][pc1][pr2]);
                                }
                            }
                        }
                    }

                    if (bestPrev == numeric_limits<int>::min()) continue;
                    dpNew[r1][c1][r2] = bestPrev + cherries;
                }
            }
            dp = move(dpNew);
        }

        return max(0, dp[n - 1][n - 1][n - 1]);
    }
};
