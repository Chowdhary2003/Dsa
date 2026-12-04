// Problem: Partition Equal Subset Sum
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/partition-equal-subset-sum.md.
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
#include <numeric>  // for std::accumulate

class Solution {
public:
    bool canPartition(const std::vector<int>& nums) {
        int total_sum = std::accumulate(nums.begin(), nums.end(), 0);
        // If total sum is odd, can't split equally
        if (total_sum % 2 != 0) return false;

        int target = total_sum / 2;
        // dp[s] = whether a subset with sum s is achievable
        std::vector<bool> dp(target + 1, false);
        dp[0] = true;  // zero sum is always achievable (empty subset)

        for (int num : nums) {
            // Traverse backwards to avoid using the same element multiple times
            for (int s = target; s >= num; --s) {
                dp[s] = dp[s] || dp[s - num];
            }
            if (dp[target]) return true;  // early exit optimization
        }

        return dp[target];
    }
};
