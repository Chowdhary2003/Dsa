// Problem: Optimal binary search tree
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/optimal-binary-search-tree.md.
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
using namespace std;

// Helper to compute prefix sum
vector<int> computePrefixSums(const vector<int>& freq) {
    int n = freq.size();
    vector<int> prefix(n + 1, 0); // prefix[i] = sum of freq[0..i-1]
    for (int i = 0; i < n; ++i) {
        prefix[i + 1] = prefix[i] + freq[i];
    }
    return prefix;
}

// Returns sum of freq[i..j] using prefix sum
int rangeSum(const vector<int>& prefix, int i, int j) {
    return prefix[j + 1] - prefix[i];
}

// Returns the minimal total search cost
int optimalBST(const vector<int>& keys, const vector<int>& freq) {
    int n = keys.size();
    if (n == 0) return 0;

    vector<vector<int>> dp(n, vector<int>(n, 0));
    vector<int> prefix = computePrefixSums(freq);

    for (int len = 1; len <= n; ++len) {
        for (int i = 0; i <= n - len; ++i) {
            int j = i + len - 1;
            dp[i][j] = numeric_limits<int>::max();

            // Try all keys[i..j] as root
            for (int r = i; r <= j; ++r) {
                int left = (r > i) ? dp[i][r - 1] : 0;
                int right = (r < j) ? dp[r + 1][j] : 0;
                int totalCost = left + right + rangeSum(prefix, i, j);
                dp[i][j] = min(dp[i][j], totalCost);
            }
        }
    }

    return dp[0][n - 1];
}
