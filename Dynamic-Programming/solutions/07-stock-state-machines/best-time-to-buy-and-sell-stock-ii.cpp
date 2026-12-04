// Problem: Best Time to Buy and Sell Stock II
// Extracted from the final C++ implementation block in problem-notes/07-stock-state-machines/best-time-to-buy-and-sell-stock-ii.md.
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
#include <numeric> // for accumulate
using namespace std;

// C++17 solution
int maxProfit(const vector<int>& prices) {
    int profit = 0;

    // Iterate through price deltas
    for (size_t i = 1; i < prices.size(); ++i) {
        int delta = prices[i] - prices[i - 1];
        if (delta > 0) {
            profit += delta; // Take every opportunity for profit
        }
    }

    return profit;
}
