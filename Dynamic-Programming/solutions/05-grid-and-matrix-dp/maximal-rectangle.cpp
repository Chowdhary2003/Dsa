// Problem: Maximal Rectangle
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/maximal-rectangle.md.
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
#include <iostream>

using namespace std;

int largestRectangleArea(const vector<int>& heights) {
    stack<int> stk;
    int maxArea = 0;
    vector<int> extendedHeights = heights;
    extendedHeights.push_back(0);  // Add a 0 at the end to flush out remaining bars
    
    for (int i = 0; i < extendedHeights.size(); ++i) {
        while (!stk.empty() && extendedHeights[i] < extendedHeights[stk.top()]) {
            int height = extendedHeights[stk.top()];
            stk.pop();
            int width = stk.empty() ? i : i - stk.top() - 1;
            maxArea = max(maxArea, height * width);
        }
        stk.push(i);
    }
    return maxArea;
}

int maximalRectangle(vector<vector<char>>& matrix) {
    if (matrix.empty() || matrix[0].empty()) return 0;
    
    int rows = matrix.size();
    int cols = matrix[0].size();
    vector<int> height(cols, 0);
    int maxArea = 0;
    
    for (int i = 0; i < rows; ++i) {
        // Build the height histogram for the current row
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == '1') {
                height[j]++;
            } else {
                height[j] = 0;
            }
        }
        
        // Find the largest rectangle for the current histogram (current row's heights)
        maxArea = max(maxArea, largestRectangleArea(height));
    }
    
    return maxArea;
}
