// Problem: Knapsack with Duplicate Items
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/knapsack-with-duplicate-items.md.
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

// C++17 and above
int unboundedKnapsack(int capacity, const std::vector<int>& wt, const std::vector<int>& val) {
    int n = wt.size();
    std::vector<int> dp(capacity + 1, 0); // dp[w] = max value for weight w

    for (int w = 0; w <= capacity; ++w) {
        for (int i = 0; i < n; ++i) {
            if (wt[i] <= w) {
                dp[w] = std::max(dp[w], dp[w - wt[i]] + val[i]);
            }
        }
    }
    return dp[capacity];
}
