// Problem: 0 - 1 Knapsack Problem
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/0-1-knapsack-problem.md.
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
#include <iostream>

// Assumes: weights.size() == values.size()
int knapsack01(int W, const std::vector<int>& weights, const std::vector<int>& values) {
    const int n = weights.size();
    std::vector<int> dp(W + 1, 0); // dp[w] = max value for weight w

    for (int i = 0; i < n; ++i) {
        int wt = weights[i];
        int val = values[i];
        // Iterate in reverse to avoid using the same item more than once
        for (int w = W; w >= wt; --w) {
            dp[w] = std::max(dp[w], dp[w - wt] + val);
        }
    }
    return dp[W]; // Max value at full capacity
}
