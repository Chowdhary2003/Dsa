// Problem: House Robber II
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/house-robber-ii.md.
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
    int rob(vector<int>& nums) {
        int n = nums.size();
        if (n == 1) return nums[0];
        if (n == 2) return std::max(nums[0], nums[1]);

        // Helper function to solve the linear version of the problem
        auto rob_linear = [](const std::vector<int>& houses) -> int {
            int prev1 = 0, prev2 = 0;
            for (int val : houses) {
                int take = val + prev2;   // Rob current, skip previous
                int skip = prev1;         // Skip current
                int curr = std::max(take, skip);
                prev2 = prev1;
                prev1 = curr;
            }
            return prev1;
        };

        int max_exclude_last = rob_linear(vector<int>(nums.begin(), nums.end() - 1));
        int max_exclude_first = rob_linear(vector<int>(nums.begin() + 1, nums.end()));
        return max(max_exclude_last, max_exclude_first);
    }
};
