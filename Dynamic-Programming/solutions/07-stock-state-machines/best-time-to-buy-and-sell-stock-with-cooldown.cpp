// Problem: Best Time to Buy and Sell Stock with Cooldown
// Extracted from the final C++ implementation block in problem-notes/07-stock-state-machines/best-time-to-buy-and-sell-stock-with-cooldown.md.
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
    int maxProfit(const vector<int>& prices) {
        if (prices.empty()) return 0;

        int n = prices.size();
        int hold = -prices[0]; // Bought on day 0
        int sold = 0;          // Profit after selling
        int rest = 0;          // Resting/cooldown state

        for (int i = 1; i < n; ++i) {
            int prev_hold = hold;
            int prev_sold = sold;
            int prev_rest = rest;

            hold = std::max(prev_hold, prev_rest - prices[i]); // Buy or hold
            sold = prev_hold + prices[i];                      // Sell
            rest = max(prev_rest, prev_sold);             // Rest or cooldown
        }

        // The max profit is in the "not holding" states
        return max(sold, rest);
    }
};
