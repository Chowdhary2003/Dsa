// Problem: Longest Palindromic Subsequence
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/longest-palindromic-subsequence.md.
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
#include <algorithm>

int longestPalindromeSubseq(const string& s) {
    int n = s.length();
    // DP table where dp[i][j] will store the length of longest palindromic subsequence in s[i..j]
    vector<vector<int>> dp(n, vector<int>(n, 0));

    // Base case: every single character is a palindrome of length 1
    for (int i = 0; i < n; ++i) {
        dp[i][i] = 1;
    }

    // Build the DP table
    for (int len = 2; len <= n; ++len) { // length of the current substring
        for (int i = 0; i <= n - len; ++i) {
            int j = i + len - 1; // j is the end index of the current substring
            if (s[i] == s[j]) {
                dp[i][j] = dp[i + 1][j - 1] + 2; // Include both s[i] and s[j]
            } else {
                dp[i][j] = std::max(dp[i + 1][j], dp[i][j - 1]); // Exclude one character at a time
            }
        }
    }

    // The answer will be stored in dp[0][n-1]
    return dp[0][n - 1];
}
