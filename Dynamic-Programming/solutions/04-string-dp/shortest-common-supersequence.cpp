// Problem: Shortest Common Supersequence
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/shortest-common-supersequence.md.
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
#include <string>
using namespace std;

// Function to compute the shortest common supersequence
string shortestCommonSupersequence(const string& str1, const string& str2) {
    int m = str1.size(), n = str2.size();
    // DP table for LCS
    vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

    // Fill DP table
    for (int i = 1; i <= m; ++i)
        for (int j = 1; j <= n; ++j)
            if (str1[i - 1] == str2[j - 1])
                dp[i][j] = 1 + dp[i - 1][j - 1];
            else
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);

    // Reconstruct SCS using the DP table
    string result;
    int i = m, j = n;
    while (i > 0 && j > 0) {
        if (str1[i - 1] == str2[j - 1]) {
            result.push_back(str1[i - 1]);
            --i; --j;
        } else if (dp[i - 1][j] >= dp[i][j - 1]) {
            result.push_back(str1[i - 1]);
            --i;
        } else {
            result.push_back(str2[j - 1]);
            --j;
        }
    }

    // Add remaining characters
    while (i > 0) result.push_back(str1[--i]);
    while (j > 0) result.push_back(str2[--j]);

    // Reverse the result since we built it backwards
    reverse(result.begin(), result.end());
    return result;
}
