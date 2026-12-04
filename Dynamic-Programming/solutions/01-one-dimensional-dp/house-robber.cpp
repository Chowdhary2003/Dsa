// Problem: House Robber
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/house-robber.md.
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
    int rob(const vector<int>& nums) {
        int n = nums.size();
        if (n == 0) return 0;
        if (n == 1) return nums[0];

        int prev2 = 0;         // dp[i - 2]
        int prev1 = nums[0];   // dp[i - 1]

        for (int i = 1; i < n; ++i) {
            int curr = max(prev1, nums[i] + prev2); // dp[i]
            prev2 = prev1;
            prev1 = curr;
        }
        return prev1;
    }
};
