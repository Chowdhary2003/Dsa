// Problem: Palindrome Partitioning II
// Extracted from the final C++ implementation block in problem-notes/06-interval-and-counting-dp/palindrome-partitioning-ii.md.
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
#include <climits>
using namespace std;

class Solution {
public:
    int minCut(const string& s) {
        int n = (int)s.size();
        if (n <= 1) return 0;

        // Step 1: Precompute palindrome substrings with classic length-based DP
        vector<vector<bool>> isPalindrome(n, vector<bool>(n, false));
        for (int i = 0; i < n; ++i) {
            isPalindrome[i][i] = true;  // single chars are palindromes
        }

        for (int len = 2; len <= n; ++len) {
            for (int i = 0; i <= n - len; ++i) {
                int j = i + len - 1;
                isPalindrome[i][j] = (s[i] == s[j]) && (len == 2 || isPalindrome[i + 1][j - 1]);
            }
        }

        // Step 2: DP array to track min cuts needed for s[0..i]
        vector<int> dp(n, INT_MAX);

        for (int i = 0; i < n; ++i) {
            if (isPalindrome[0][i]) {
                dp[i] = 0;  // whole substring s[0..i] is palindrome => no cuts needed
            } else {
                for (int j = 1; j <= i; ++j) {
                    if (isPalindrome[j][i]) {
                        dp[i] = min(dp[i], dp[j - 1] + 1);
                    }
                }
            }
        }

        return dp[n - 1];
    }
};
