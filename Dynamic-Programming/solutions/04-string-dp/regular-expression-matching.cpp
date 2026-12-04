// Problem: Regular Expression Matching
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/regular-expression-matching.md.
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

#include <string>
#include <vector>

class Solution {
public:
    bool isMatch(const std::string& s, const std::string& p) {
        int m = (int)s.size();
        int n = (int)p.size();
        // dp[i][j] = whether s[i:] matches p[j:]
        std::vector<std::vector<bool>> dp(m + 1, std::vector<bool>(n + 1, false));

        dp[m][n] = true;  // empty string matches empty pattern

        // Fill dp from the end towards start
        for (int i = m; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                bool firstMatch = (i < m) && (p[j] == s[i] || p[j] == '.');

                if (j + 1 < n && p[j + 1] == '*') {
                    // '*' can mean zero occurrence or more occurrences if first matches
                    dp[i][j] = dp[i][j + 2] || (firstMatch && dp[i + 1][j]);
                } else {
                    // no '*' follows, so must match first char and rest
                    dp[i][j] = firstMatch && dp[i + 1][j + 1];
                }
            }
        }
        return dp[0][0];
    }
};
