// Problem: Climbing Stairs
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/climbing-stairs.md.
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

class Solution {
public:
    // Computes the number of distinct ways to climb n steps
    int climbStairs(int n) {
        if (n <= 2) return n; // Base cases: 1->1 way, 2->2 ways

        int prev2 = 1; // ways to climb to step 1
        int prev1 = 2; // ways to climb to step 2
        int current = 0;

        // Compute dp iteratively from step 3 to n
        for (int i = 3; i <= n; ++i) {
            current = prev1 + prev2;  // dp[i] = dp[i-1] + dp[i-2]
            prev2 = prev1;
            prev1 = current;
        }
        return current;
    }
};
