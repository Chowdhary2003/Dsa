// Problem: Best Time to Buy and Sell Stock
// Extracted from the final C++ implementation block in problem-notes/07-stock-state-machines/best-time-to-buy-and-sell-stock.md.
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

int maxProfit(const std::vector<int>& prices) {
    // Edge case: if there are less than two prices, we can't make a transaction
    if (prices.size() < 2) return 0;

    int min_price = std::numeric_limits<int>::max();
    int max_profit = 0;       // Initialize max profit as 0

    // Traverse through the prices array
    for (int price : prices) {
        // Update the minimum price seen so far
        min_price = std::min(min_price, price);

        // Calculate the potential profit if we sell at the current price
        int profit = price - min_price;

        // Update the maximum profit if the current profit is greater
        max_profit = std::max(max_profit, profit);
    }

    return max_profit;  // Return the maximum profit
}
