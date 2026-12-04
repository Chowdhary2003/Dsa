// Problem: Count Square Submatrices with All Ones
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/count-square-submatrices-with-all-ones.md.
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
#include <algorithm> // For min function
using namespace std;

int countSquares(vector<vector<int>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) return 0;
    
    int m = matrix.size(), n = matrix[0].size();
    vector<vector<int>> dp(m, vector<int>(n, 0)); // DP table
    
    int totalCount = 0; // To store the total count of squares
    
    // Iterate through the matrix
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] == 1) {
                if (i == 0 || j == 0) {
                    dp[i][j] = 1; // Edge case for the first row or column
                } else {
                    dp[i][j] = min({dp[i-1][j], dp[i][j-1], dp[i-1][j-1]}) + 1;
                }
                totalCount += dp[i][j]; // Add the number of squares ending at (i, j)
            }
        }
    }
    
    return totalCount;
}
