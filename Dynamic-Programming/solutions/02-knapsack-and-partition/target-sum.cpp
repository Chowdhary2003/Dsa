// Problem: Target Sum
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/target-sum.md.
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
#include <iostream>
#include <limits>

class Solution {
public:
    int findTargetSumWays(vector<int>& nums, int target) {
        int sum = 0;
        for (int num : nums) {
            sum += num;
        }

        // Check if the target is outside the possible range
        if (target > sum || target < -sum || (target + sum) % 2 != 0) {
            return 0;
        }

        // Calculate the subset sum S1
        int S1 = (target + sum) / 2;

        // Prevent overflow or large vector creation
        if (S1 > numeric_limits<int>::max() / 2) {
            return 0;  // Exit early if S1 is too large for a reasonable vector size
        }

        // DP array, where dp[i] stores the number of ways to get sum i
        vector<int> dp(S1 + 1, 0);
        dp[0] = 1;  // There's one way to get sum 0 (by choosing no elements)

        // Fill the DP table
        for (int num : nums) {
            for (int i = S1; i >= num; --i) {
                dp[i] += dp[i - num];
            }
        }

        return dp[S1];
    }
};
