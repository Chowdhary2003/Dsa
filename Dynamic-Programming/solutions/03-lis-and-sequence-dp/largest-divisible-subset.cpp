// Problem: Largest Divisible Subset
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/largest-divisible-subset.md.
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

vector<int> largestDivisibleSubset(vector<int>& nums) {
    if (nums.empty()) return {};
    
    // Step 1: Sort the numbers to simplify checking divisibility
    sort(nums.begin(), nums.end());
    
    int n = nums.size();
    
    // Step 2: dp[i] represents the size of the largest divisible subset ending at nums[i]
    vector<int> dp(n, 1);
    vector<int> parent(n, -1);  // To reconstruct the path of the largest subset
    
    int maxSize = 1;
    int maxIndex = 0;
    
    // Step 3: Dynamic Programming - Find the largest subset
    for (int i = 1; i < n; ++i) {
        for (int j = 0; j < i; ++j) {
            if (nums[i] % nums[j] == 0 && dp[i] < dp[j] + 1) {
                dp[i] = dp[j] + 1;
                parent[i] = j;
            }
        }
        if (dp[i] > maxSize) {
            maxSize = dp[i];
            maxIndex = i;
        }
    }
    
    // Step 4: Reconstruct the subset
    vector<int> result;
    while (maxIndex != -1) {
        result.push_back(nums[maxIndex]);
        maxIndex = parent[maxIndex];
    }
    
    // Step 5: Reverse the result to get the subset in increasing order
    reverse(result.begin(), result.end());
    return result;
}
