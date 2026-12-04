// Problem: Minimum Cost to Cut a Stick
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/minimum-cost-to-cut-a-stick.md.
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
#include <climits>

using namespace std;

class Solution {
public:
    int minCost(int n, vector<int>& cuts) {
        // Add the endpoints of the stick (0 and n) to the cuts array
        cuts.push_back(0);
        cuts.push_back(n);
        sort(cuts.begin(), cuts.end());  // Sort the cuts
        
        // Create a DP table, initialized to 0
        int size = cuts.size();
        vector<vector<int>> dp(size, vector<int>(size, 0));

        // Fill the DP table
        for (int length = 2; length < size; ++length) {
            for (int i = 0; i + length < size; ++i) {
                int j = i + length;
                dp[i][j] = INT_MAX;
                for (int k = i + 1; k < j; ++k) {
                    // Cost of cutting between cuts[i] and cuts[j], plus the subproblem costs
                    dp[i][j] = min(dp[i][j], dp[i][k] + dp[k][j] + cuts[j] - cuts[i]);
                }
            }
        }

        return dp[0][size - 1];
    }
};
