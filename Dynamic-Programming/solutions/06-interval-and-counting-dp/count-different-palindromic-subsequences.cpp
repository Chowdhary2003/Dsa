// Problem: Count Different Palindromic Subsequences
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/count-different-palindromic-subsequences.md.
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

using namespace std;

class Solution {
public:
    int countPalindromicSubsequences(string s) {
        constexpr int MOD = 1'000'000'007;
        int n = s.size();
        vector<vector<int>> dp(n, vector<int>(n, 0));

        // Base case: single characters
        for (int i = 0; i < n; ++i)
            dp[i][i] = 1;

        // Build up substrings from length 2 to n
        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i + len - 1 < n; ++i) {
                int j = i + len - 1;
                if (s[i] == s[j]) {
                    int l = i + 1, r = j - 1;

                    // Find first and last occurrence of s[i] between (i+1, j-1)
                    while (l <= r && s[l] != s[i]) ++l;
                    while (l <= r && s[r] != s[i]) --r;

                    if (l > r) {
                        // No matching character inside
                        dp[i][j] = (2 * dp[i + 1][j - 1] + 2) % MOD;
                    } else if (l == r) {
                        // One matching character
                        dp[i][j] = (2 * dp[i + 1][j - 1] + 1) % MOD;
                    } else {
                        // More than one matching character
                        dp[i][j] = ((2 * dp[i + 1][j - 1]) % MOD - dp[l + 1][r - 1] + MOD) % MOD;
                    }
                } else {
                    dp[i][j] = ((dp[i + 1][j] + dp[i][j - 1]) % MOD - dp[i + 1][j - 1] + MOD) % MOD;
                }
            }
        }

        return dp[0][n - 1];
    }
};
