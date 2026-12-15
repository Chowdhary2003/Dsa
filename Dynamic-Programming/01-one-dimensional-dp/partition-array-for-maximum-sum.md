# Partition Array for Maximum Sum

> **Pattern family:** One-dimensional DP and linear state  
> **Reference implementation:** [`partition-array-for-maximum-sum.cpp`](../../solutions/01-one-dimensional-dp/partition-array-for-maximum-sum.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

***Problem:***
```
Given an integer array arr, partition the array into (contiguous) subarrays of length at most k. After partitioning, each subarray has their values changed to become the maximum value of that subarray.

Return the largest sum of the given array after partitioning. Test cases are generated so that the answer fits in a 32-bit integer.
```



***Complexity:***
```
       Time Complexity: O(n * k)
       Space Complexity: O(n)
```



***Code:***
```cpp
#include <vector>
#include <algorithm>
#include <climits>

class Solution {
public:
    int maxSumAfterPartitioning(vector<int>& arr, int k) {
        int n = arr.size();
        vector<int> dp(n + 1, 0);  // dp[i] stores the maximum sum we can get for arr[0...i-1]

        // Iterate through the array
        for (int i = 1; i <= n; ++i) {
            int maxElemInSubarray = INT_MIN;
            
            // Check subarrays of size 1 to k that end at position i-1
            for (int j = 1; j <= k && i - j >= 0; ++j) {
                maxElemInSubarray = max(maxElemInSubarray, arr[i - j]);
                dp[i] = max(dp[i], dp[i - j] + maxElemInSubarray * j);
            }
        }
        
        return dp[n];
    }
};
```


***Testcases:***
```
Input: arr = [1,15,7,9,2,5,10], k = 3
Output: 84
Explanation: arr becomes [15,15,15,9,10,10,10]
```

```
Input: arr = [1,4,1,5,7,3,6,1,9,9,3], k = 4
Output: 83
```

```
Input: arr = [1], k = 1
Output: 1
```
