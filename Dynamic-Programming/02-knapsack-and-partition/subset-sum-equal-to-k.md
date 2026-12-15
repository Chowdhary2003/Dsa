# Subset Sum Equal To K

> **Pattern family:** Knapsack, subset sum, and partition DP  
> **Reference implementation:** [`subset-sum-equal-to-k.cpp`](../../solutions/02-knapsack-and-partition/subset-sum-equal-to-k.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

# Subset Sum Equal To K

**Problem statement:** The original `.cpp` file contains an implementation but does not include a complete problem statement. The title is taken from the source filename; consult the original problem source for exact wording, constraints, and examples.

**C++ implementation:**
```cpp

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
```
