// Problem: Total number of possible BST's and BT's with n keys
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/total-number-of-possible-bst-s-and-bt-s-with-n-keys.md.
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

// Compute the number of unique BSTs (Catalan numbers) using DP
int numUniqueBST(int n) {
    std::vector<int> dp(n + 1, 0);
    dp[0] = 1; // empty tree
    
    for (int nodes = 1; nodes <= n; ++nodes) {
        for (int root = 1; root <= nodes; ++root) {
            dp[nodes] += dp[root - 1] * dp[nodes - root];
        }
    }
    return dp[n];
}

// Compute the nth Catalan number using DP (reusing from numUniqueBST)
long long catalan(int n) {
    std::vector<long long> dp(n + 1, 0);
    dp[0] = 1;
    for (int i = 1; i <= n; ++i) {
        for (int j = 0; j < i; ++j) {
            dp[i] += dp[j] * dp[i - 1 - j];
        }
    }
    return dp[n];
}

// Compute number of unique binary trees with n labeled nodes
// number_of_trees = catalan(n) * n!
long long factorial(int n) {
    long long f = 1;
    for (int i = 2; i <= n; ++i)
        f *= i;
    return f;
}
