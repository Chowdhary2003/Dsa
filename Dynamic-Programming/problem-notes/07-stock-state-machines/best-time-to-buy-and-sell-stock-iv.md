# Best Time to Buy and Sell Stock IV

> **Pattern family:** Stock DP and state machines  
> **Reference implementation:** [`best-time-to-buy-and-sell-stock-iv.cpp`](../../solutions/07-stock-state-machines/best-time-to-buy-and-sell-stock-iv.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

***Problem:***
```
You are given an integer array prices where prices[i] is the price of a given stock on the ith day, and an integer k.

Find the maximum profit you can achieve. You may complete at most k transactions: i.e. you may buy at most k times and sell at most k times.

Note: You may not engage in multiple transactions simultaneously (i.e., you must sell the stock before you buy again).
```



***Complexity:***
```
       Time Complexity: O(k * n)
       Space Complexity: O(k * n)
```



***Code:***
```cpp
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    int maxProfit(int k, const vector<int>& prices) {
        int n = prices.size();
        if (n == 0 || k == 0) return 0;

        // Optimization: If k >= n/2, we can perform unlimited transactions
        if (k >= n / 2) {
            int profit = 0;
            for (int i = 1; i < n; ++i) {
                if (prices[i] > prices[i - 1])
                    profit += prices[i] - prices[i - 1];
            }
            return profit;
        }

        // DP array: dp[t][d] = max profit using at most t transactions by day d
        vector<vector<int>> dp(k + 1, vector<int>(n, 0));

        for (int t = 1; t <= k; ++t) {
            int maxDiff = -prices[0]; // Max of (dp[t-1][j] - prices[j])
            for (int d = 1; d < n; ++d) {
                dp[t][d] = max(dp[t][d - 1], prices[d] + maxDiff);
                maxDiff = max(maxDiff, dp[t - 1][d] - prices[d]);
            }
        }

        return dp[k][n - 1];
    }
};
```


***Testcases:***
```
Input: k = 2, prices = [2,4,1]
Output: 2
Explanation: Buy on day 1 (price = 2) and sell on day 2 (price = 4), profit = 4-2 = 2.
```

```
Input: k = 2, prices = [3,2,6,5,0,3]
Output: 7
Explanation: Buy on day 2 (price = 2) and sell on day 3 (price = 6), profit = 6-2 = 4. Then buy on day 5 (price = 0) and sell on day 6 (price = 3), profit = 3-0 = 3.
```
