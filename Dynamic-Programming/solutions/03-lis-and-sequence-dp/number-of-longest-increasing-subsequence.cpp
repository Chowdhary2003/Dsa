// Problem: Number of Longest Increasing Subsequence
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/number-of-longest-increasing-subsequence.md.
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
    int findNumberOfLIS(vector<int>& nums) {
        if (nums.empty()) return 0;

        int n = nums.size();
        vector<int> dp(n, 1);  // dp[i] will store the length of LIS ending at index i
        vector<int> count(n, 1);  // count[i] will store the number of LIS ending at index i

        int maxLen = 1;

        for (int i = 1; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[i] > nums[j]) {  // strictly increasing condition
                    if (dp[j] + 1 > dp[i]) {
                        dp[i] = dp[j] + 1;
                        count[i] = count[j];  // reset count[i] to count[j]
                    } else if (dp[j] + 1 == dp[i]) {
                        count[i] += count[j];  // add count[j] to count[i]
                    }
                }
            }
            maxLen = max(maxLen, dp[i]);
        }

        int result = 0;
        for (int i = 0; i < n; ++i) {
            if (dp[i] == maxLen) {
                result += count[i];
            }
        }

        return result;
    }
};
