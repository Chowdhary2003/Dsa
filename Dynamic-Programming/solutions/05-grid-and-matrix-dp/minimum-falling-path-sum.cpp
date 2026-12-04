// Problem: Minimum Falling Path Sum
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/minimum-falling-path-sum.md.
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
#include <algorithm>
#include <climits>
using namespace std;

int minFallingPathSum(vector<vector<int>>& matrix) {
    int n = matrix.size();
    
    // If the matrix is empty, return 0
    if (n == 0) return 0;
    
    // Initialize the first row of dp as the first row of matrix
    vector<int> prev = matrix[0];
    
    // Process rows starting from the second row
    for (int r = 1; r < n; ++r) {
        vector<int> curr(n, INT_MAX);  // Current row dp array
        
        for (int c = 0; c < n; ++c) {
            // Calculate the minimum sum for the current element
            // The valid columns from the previous row are c-1, c, c+1
            if (c > 0) curr[c] = min(curr[c], prev[c-1] + matrix[r][c]);
            curr[c] = min(curr[c], prev[c] + matrix[r][c]);
            if (c < n - 1) curr[c] = min(curr[c], prev[c+1] + matrix[r][c]);
        }
        
        // Move the current row as the previous row for the next iteration
        prev = curr;
    }
    
    // Return the minimum value from the last row of dp
    return *min_element(prev.begin(), prev.end());
}
