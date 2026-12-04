// Problem: Coin Change
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/coin-change.md.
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
#include <limits>

int coinChange(const vector<int>& coins, int amount) {
    const int INF = amount + 1; // Safe upper bound for DP values
    vector<int> dp(amount + 1, INF);
    dp[0] = 0; // Base case: 0 coins to make amount 0

    for (int coin : coins) {
        for (int i = coin; i <= amount; ++i) {
            dp[i] = min(dp[i], dp[i - coin] + 1);
        }
    }

    return dp[amount] == INF ? -1 : dp[amount];
}
