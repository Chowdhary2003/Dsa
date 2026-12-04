// Problem: Fractional Knapsack
// Extracted from the final C++ implementation block in problem-notes/08-adjacent-greedy-graph-and-parsing/fractional-knapsack.md.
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
#include <iomanip>
#include <iostream>

using namespace std;

struct Item {
    double value;
    double weight;

    // Compute value/weight ratio
    double ratio() const {
        return value / weight;
    }
};

double fractionalKnapsack(const vector<int>& val, const vector<int>& wt, int capacity) {
    int n = val.size();
    vector<Item> items(n);

    // Build items from input arrays
    for (int i = 0; i < n; ++i) {
        items[i] = {static_cast<double>(val[i]), static_cast<double>(wt[i])};
    }

    // Sort by descending value-to-weight ratio
    sort(items.begin(), items.end(), [](const Item& a, const Item& b) {
        return a.ratio() > b.ratio();
    });

    double totalValue = 0.0;
    double remainingCapacity = static_cast<double>(capacity);

    for (const auto& item : items) {
        if (remainingCapacity <= 0)
            break;

        if (item.weight <= remainingCapacity) {
            // Take full item
            totalValue += item.value;
            remainingCapacity -= item.weight;
        } else {
            // Take fraction of item
            totalValue += item.ratio() * remainingCapacity;
            remainingCapacity = 0;
        }
    }

    // Round to 6 decimal places
    return round(totalValue * 1e6) / 1e6;
}
