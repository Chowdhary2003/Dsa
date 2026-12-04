// Problem: Minimum Insertion Steps to Make a String Palindrome
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/minimum-insertion-steps-to-make-a-string-palindrome.md.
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
#include <algorithm>

int minInsertionsToMakePalindrome(const string& s) {
    int n = s.size();
    string rev = s;
    reverse(rev.begin(), rev.end());

    // dp[i][j] = length of LCS of s[0..i-1] and rev[0..j-1]
    vector<vector<int>> dp(n + 1, vector<int>(n + 1, 0));

    // Fill the DP table
    for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (s[i - 1] == rev[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1] + 1;
            } else {
                dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }
    }

    int lpsLength = dp[n][n];
    return n - lpsLength; // minimum insertions = total length - LPS
}
