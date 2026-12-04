// Problem: Ways To Make Coin Change
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/ways-to-make-coin-change.md.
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

long long int count(int coins[], int N, int sum) {
    // Create a vector to store the number of ways to make change for each value
    vector<long long> dp(sum + 1, 0);
    
    // Base case: There is 1 way to make change for 0
    dp[0] = 1;
    
    // Iterate over each coin denomination
    for (int i = 0; i < N; i++) {
        // Calculate the number of ways to make change for each value
        for (int j = coins[i]; j <= sum; j++) {
            // Add the number of ways to make the remaining value
            dp[j] += dp[j - coins[i]];
        }
    }
    
    // Return the total number of ways to make change for the given value
    return dp[sum];
}
