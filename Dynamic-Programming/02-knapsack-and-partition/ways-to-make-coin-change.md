# Ways To Make Coin Change

> **Pattern family:** Knapsack, subset sum, and partition DP  
> **Reference implementation:** [`ways-to-make-coin-change.cpp`](../../solutions/02-knapsack-and-partition/ways-to-make-coin-change.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

# Ways To Make Coin Change

**Problem statement:** The original `.cpp` file contains an implementation but does not include a complete problem statement. The title is taken from the source filename; consult the original problem source for exact wording, constraints, and examples.

**C++ implementation:**
```cpp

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
```
