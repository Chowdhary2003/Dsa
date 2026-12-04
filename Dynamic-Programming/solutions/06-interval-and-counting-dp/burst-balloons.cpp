// Problem: Burst Balloons
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/burst-balloons.md.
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

class Solution {
public:
    int maxCoins(const std::vector<int>& nums) {
        const size_t n = nums.size();

        // Augment the input array with virtual balloons having value 1 at both ends
        std::vector<int> balloons(n + 2, 1);
        for (size_t i = 0; i < n; ++i) {
            balloons[i + 1] = nums[i];
        }

        // dp[i][j] stores max coins from bursting balloons strictly between i and j
        std::vector<std::vector<int>> dp(n + 2, std::vector<int>(n + 2, 0));

        // Consider subintervals of increasing length
        for (size_t len = 2; len <= n + 1; ++len) {
            for (size_t left = 0; left <= n + 1 - len; ++left) {
                size_t right = left + len;
                // Try bursting each balloon k last in (left, right)
                for (size_t k = left + 1; k < right; ++k) {
                    int coins = dp[left][k] + 
                                balloons[left] * balloons[k] * balloons[right] + 
                                dp[k][right];
                    dp[left][right] = std::max(dp[left][right], coins);
                }
            }
        }

        // Result is max coins from bursting all balloons between 0 and n+1
        return dp[0][n + 1];
    }
};
