// Problem: Triangle
// Extracted from the final C++ implementation block in problem-notes/05-grid-and-matrix-dp/triangle.md.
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

int minimumTotal(std::vector<std::vector<int>>& triangle) {
    // Start from the second-last row and move upwards
    for (int row = triangle.size() - 2; row >= 0; --row) {
        // Update each element in the row to be the minimum of the two adjacent elements in the row below
        for (int col = 0; col <= row; ++col) {
            triangle[row][col] += std::min(triangle[row + 1][col], triangle[row + 1][col + 1]);
        }
    }

    // The top element now contains the minimum path sum
    return triangle[0][0];
}
