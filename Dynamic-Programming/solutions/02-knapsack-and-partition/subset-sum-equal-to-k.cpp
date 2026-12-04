// Problem: Subset Sum Equal To K
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/subset-sum-equal-to-k.md.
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

bool isSubsetSum(vector<int> arr, int sum) {
    // Create a boolean array to store the subset sum possibilities
    vector<bool> dp(sum + 1, false);
    
    // Base case: If the target is 0, an empty subset can achieve this sum
    dp[0] = true;
    
    // Fill the subset sum array
    for (int num : arr) {
        for (int j = sum; j >= num; j--) {
            dp[j] = dp[j] || dp[j - num];
        }
    }
    
    // The last element in the array will contain the result
    return dp[sum];
}
