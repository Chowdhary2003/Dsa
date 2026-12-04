// Problem: Matrix Chain Multiplication
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/matrix-chain-multiplication.md.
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

#include <iostream>
#include <vector>
#include <limits>

int matrixChainMultiplication(const std::vector<int>& arr) {
    const int n = arr.size();
    if (n <= 2) return 0; // only one matrix, no multiplication

    // dp[i][j] = min cost to multiply matrices from i to j
    std::vector<std::vector<int>> dp(n, std::vector<int>(n, 0));

    // l = chain length
    for (int len = 2; len < n; ++len) {
        for (int i = 1; i < n - len + 1; ++i) {
            int j = i + len - 1;
            dp[i][j] = std::numeric_limits<int>::max();
            for (int k = i; k < j; ++k) {
                // Cost = cost of multiplying left + right + cost of multiplying results
                int cost = dp[i][k] + dp[k+1][j] + arr[i-1]*arr[k]*arr[j];
                dp[i][j] = std::min(dp[i][j], cost);
            }
        }
    }
    return dp[1][n - 1]; // min cost to multiply matrices 1 to n-1
}
