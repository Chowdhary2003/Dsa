// Problem: Russian Doll Envelopes
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/russian-doll-envelopes.md.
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

int maxEnvelopes(std::vector<std::vector<int>>& envelopes) {
    // Step 1: Sort envelopes
    std::sort(envelopes.begin(), envelopes.end(), [](const auto& a, const auto& b) {
        if (a[0] == b[0])
            return a[1] > b[1]; // Descending height if widths are equal
        return a[0] < b[0];     // Ascending width
    });

    // Step 2: Extract heights
    std::vector<int> heights;
    for (const auto& env : envelopes) {
        heights.push_back(env[1]);
    }

    // Step 3: Perform LIS on heights
    std::vector<int> dp;
    for (int h : heights) {
        auto it = std::lower_bound(dp.begin(), dp.end(), h);
        if (it == dp.end()) {
            dp.push_back(h);
        } else {
            *it = h; // Replace with smaller value
        }
    }

    return dp.size(); // Length of LIS
}
