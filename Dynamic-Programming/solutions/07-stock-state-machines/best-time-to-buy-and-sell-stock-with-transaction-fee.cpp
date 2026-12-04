// Problem: Best Time to Buy and Sell Stock with Transaction Fee
// Extracted from the final C++ implementation block in problem-notes/07-stock-state-machines/best-time-to-buy-and-sell-stock-with-transaction-fee.md.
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

int maxProfit(std::vector<int>& prices, int fee) {
    if (prices.empty()) return 0;

    int cash = 0;                  // Max profit when not holding stock
    int hold = -prices[0];        // Max profit when holding stock (after buying on day 0)

    for (size_t i = 1; i < prices.size(); ++i) {
        cash = std::max(cash, hold + prices[i] - fee); // Sell today if profitable
        hold = std::max(hold, cash - prices[i]);       // Buy today if beneficial
    }

    return cash; // Max profit ends in 'not holding' state
}
