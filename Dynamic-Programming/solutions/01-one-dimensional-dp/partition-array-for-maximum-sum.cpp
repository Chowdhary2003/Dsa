// Problem: Partition Array for Maximum Sum
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/partition-array-for-maximum-sum.md.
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

class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> dp(n + 1, 0);  // dp[i] stores the maximum sum we can get for arr[0...i-1]

        // Iterate through the array
        for (int i = 1; i <= n; ++i) {
            int maxElemInSubarray = INT_MIN;
            
            // Check subarrays of size 1 to k that end at position i-1
            for (int j = 1; j <= k && i - j >= 0; ++j) {
                maxElemInSubarray = max(maxElemInSubarray, arr[i - j]);
                dp[i] = max(dp[i], dp[i - j] + maxElemInSubarray * j);
            }
        }
        
        return dp[n];
    }
};
