// Problem: Longest Increasing Subsequence
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/longest-increasing-subsequence.md.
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
#include <algorithm> // for std::lower_bound

class Solution {
public:
    int lengthOfLIS(const std::vector<int>& nums) {
        std::vector<int> tails;  // tails[i] = smallest tail of LIS with length i+1

        for (int num : nums) {
            // Find insertion point via binary search
            auto it = std::lower_bound(tails.begin(), tails.end(), num);
            if (it == tails.end()) {
                // num is greater than all tails, extend LIS
                tails.push_back(num);
            } else {
                // Replace existing tail to maintain minimal tails
                *it = num;
            }
        }

        return static_cast<int>(tails.size());
    }
};
