// Problem: Egg Dropping Puzzle
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/egg-dropping-puzzle.md.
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

int superEggDrop(int n, int k) {
    // dp[m][e]: max floors with m moves and e eggs
    std::vector<std::vector<int>> dp(k+1, std::vector<int>(n+1, 0));
    
    int m = 0; // moves
    
    // Increase moves until we can cover k floors with n eggs
    while (dp[m][n] < k) {
        ++m;
        for (int e = 1; e <= n; ++e) {
            // Formula: floors testable = 1 + floors below + floors above
            dp[m][e] = 1 + dp[m-1][e-1] + dp[m-1][e];
        }
    }
    
    return m;
}
