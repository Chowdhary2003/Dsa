// Problem: Maximum Sum Increasing Subsequence
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/maximum-sum-increasing-subsequence.md.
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

/*

    Time Complexity: O(N log N)

    Space Complexity: O(N)

    Where N is the number of dumbbells in the rack.

*/

int maxIncreasingDumbbellsSum(vector<int>& rack, int n) {

    vector<int> dp; // Stores the elements of the increasing subsequence

    // Add the first element of the rack to the dp vector

    dp.push_back(rack[0]);

    // Iterate through the remaining elements of the rack

    for (int i = 1; i < n; i++) {

        if (rack[i] > dp.back()) {

            // If the current element is greater than the last element in dp,

            // append it to the end of dp

            dp.push_back(rack[i]);

        } else {

            // If the current element is not greater, find the position where it should be inserted or replaced

            int idx = lower_bound(dp.begin(), dp.end(), rack[i]) - dp.begin();

            dp[idx] = rack[i]; // Replace the element at idx with the current element

        }

    }

    // Calculate the total weight by summing up all the elements in dp

    int totalWeight = accumulate(dp.begin(), dp.end(), 0);

    return totalWeight;

}
