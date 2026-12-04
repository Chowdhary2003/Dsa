// Problem: Building Bridges
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/building-bridges.md.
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
#include <algorithm>

using namespace std;

int maxBridges(const vector<int>& north, const vector<int>& south) {
    int n = (int)north.size();
    vector<pair<int, int>> cities(n);
    for (int i = 0; i < n; ++i) {
        cities[i] = {north[i], south[i]};
    }
    // Sort pairs by northern coordinate
    sort(cities.begin(), cities.end());

    // Extract southern coordinates in sorted northern order
    vector<int> sortedSouth(n);
    for (int i = 0; i < n; ++i) {
        sortedSouth[i] = cities[i].second;
    }

    // Find length of LIS in sortedSouth using patience sorting (binary search)
    vector<int> lis;
    for (int val : sortedSouth) {
        // Find insertion point for val in lis
        auto it = lower_bound(lis.begin(), lis.end(), val);
        if (it == lis.end()) lis.push_back(val);
        else *it = val;
    }
    return (int)lis.size();
}
