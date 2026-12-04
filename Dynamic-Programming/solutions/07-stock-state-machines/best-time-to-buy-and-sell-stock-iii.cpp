// Problem: Best Time to Buy and Sell Stock III
// Extracted from the final C++ implementation block in problem-notes/07-stock-state-machines/best-time-to-buy-and-sell-stock-iii.md.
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

int maxProfit(const std::vector<int>& prices) {
    if (prices.empty()) return 0;

    const int n = static_cast<int>(prices.size());
    std::vector<int> leftProfits(n, 0);  // Max profit in [0..i]
    std::vector<int> rightProfits(n, 0); // Max profit in [i..n-1]

    // Pass 1: left to right
    int minPrice = prices[0];
    for (int i = 1; i < n; ++i) {
        minPrice = std::min(minPrice, prices[i]);
        leftProfits[i] = std::max(leftProfits[i - 1], prices[i] - minPrice);
    }

    // Pass 2: right to left
    int maxPrice = prices[n - 1];
    for (int i = n - 2; i >= 0; --i) {
        maxPrice = std::max(maxPrice, prices[i]);
        rightProfits[i] = std::max(rightProfits[i + 1], maxPrice - prices[i]);
    }

    // Combine both profits
    int maxTotalProfit = 0;
    for (int i = 0; i < n; ++i) {
        maxTotalProfit = std::max(maxTotalProfit, leftProfits[i] + rightProfits[i]);
    }

    return maxTotalProfit;
}
