// Problem: Count possible ways to construct buildings
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/count-possible-ways-to-construct-buildings.md.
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

constexpr int MOD = 1'000'000'007;

class Solution {
public:
    int TotalWays(int N) {
        std::vector<long long> dp(N + 2, 0);
        dp[0] = 1;  // no building
        dp[1] = 2;  // build or not

        for (int i = 2; i <= N; ++i) {
            dp[i] = (dp[i - 1] + dp[i - 2]) % MOD;
        }

        long long ways = dp[N];
        return (ways * ways) % MOD;  // Square the result
    }
};
