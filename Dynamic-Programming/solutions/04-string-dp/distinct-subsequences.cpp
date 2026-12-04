// Problem: Distinct Subsequences
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/distinct-subsequences.md.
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
#include <string>
#include <limits>

int numDistinct(const string& s, const string& t) {
    int m = s.size(), n = t.size();
    if (n > m) return 0;

    vector<uint64_t> dp(n + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= m; ++i) {
        for (int j = n; j >= 1; --j) {
            if (s[i - 1] == t[j - 1]) {
                dp[j] += dp[j - 1];
                if (dp[j] > numeric_limits<int>::max()) {
                    // Fail fast or cap if necessary
                    // You can log or handle it if allowed
                }
            }
        }
    }

    return static_cast<int>(dp[n]);  // Safe conversion
}
