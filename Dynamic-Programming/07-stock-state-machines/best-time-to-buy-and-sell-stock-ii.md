# Best Time to Buy and Sell Stock II

> **Pattern family:** Stock DP and state machines  
> **Reference implementation:** [`best-time-to-buy-and-sell-stock-ii.cpp`](../../solutions/07-stock-state-machines/best-time-to-buy-and-sell-stock-ii.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

***Problem:***
```
You are given an integer array prices where prices[i] is the price of a given stock on the ith day.

On each day, you may decide to buy and/or sell the stock. You can only hold at most one share of the stock at any time. However, you can buy it then immediately sell it on the same day.

Find and return the maximum profit you can achieve.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(1)
```



***Code:***
```cpp
#include <vector>
#include <numeric> // for accumulate
using namespace std;

// C++17 solution
int maxProfit(const vector<int>& prices) {
    int profit = 0;

    // Iterate through price deltas
    for (size_t i = 1; i < prices.size(); ++i) {
        int delta = prices[i] - prices[i - 1];
        if (delta > 0) {
            profit += delta; // Take every opportunity for profit
        }
    }

    return profit;
}
```


***Testcases:***
```
Input: prices = [7,1,5,3,6,4]
Output: 7
Explanation: Buy on day 2 (price = 1) and sell on day 3 (price = 5), profit = 5-1 = 4.
Then buy on day 4 (price = 3) and sell on day 5 (price = 6), profit = 6-3 = 3.
Total profit is 4 + 3 = 7.
```

```
Input: prices = [1,2,3,4,5]
Output: 4
Explanation: Buy on day 1 (price = 1) and sell on day 5 (price = 5), profit = 5-1 = 4.
Total profit is 4.
```

```
Input: prices = [7,6,4,3,1]
Output: 0
Explanation: There is no way to make a positive profit, so we never buy the stock to achieve the maximum profit of 0.
```
