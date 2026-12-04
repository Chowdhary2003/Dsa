// Problem: Unique Paths
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/unique-paths.md.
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

// ✅ Combinatorics version: O(min(m, n)) time and O(1) space
#include <iostream>
#include <vector>
using namespace std;

int uniquePaths(int m, int n) {
    // Compute C(m+n-2, m-1) iteratively to avoid overflow
    long res = 1;
    int total = m + n - 2;
    int k = min(m - 1, n - 1);  // C(total, k)
    for (int i = 1; i <= k; ++i) {
        res = res * (total - i + 1) / i;
    }
    return static_cast<int>(res);
}
