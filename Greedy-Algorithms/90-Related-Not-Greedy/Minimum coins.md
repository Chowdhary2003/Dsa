# Coin Change (Minimum Coins)

> **Pattern:** Unbounded dynamic programming — not a greedy solution

## Problem / source context

Given an integer array of coins representing coins of different denominations and an integer amount representing a total amount of money. Return the fewest number of coins that are needed to make up that amount. If that amount of money cannot be made up by any combination of the coins, return -1. There are infinite numbers of coins of each type

## Core idea

dp[x] stores the minimum number of coins needed to make amount x. Initialize dp[0] = 0; for each positive coin, update all amounts from coin through amount so the same denomination may be reused.

## Greedy choice and correctness

For any amount x using a final coin c, the remaining amount is x-c. Considering every denomination and taking the minimum dp[x-c] + 1 examines every possible last-coin choice. The forward iteration allows unlimited use of c.

## Complexity

Time O(amount × numberOfCoins); space O(amount).

## Pitfalls and assumptions

This is dynamic programming, not greedy: choosing the largest coin first can fail for arbitrary denominations. Coin denominations must be positive. The source's name is retained for continuity, but the folder and index clearly mark it as related, not greedy.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

int coinChange(const std::vector<int>& coins, int amount) {
    if (amount < 0) return -1;

    const int inf = amount + 1;
    std::vector<int> dp(amount + 1, inf);
    dp[0] = 0;

    // Forward iteration allows unlimited use of each positive denomination.
    for (int coin : coins) {
        if (coin <= 0) continue;
        for (int value = coin; value <= amount; ++value) {
            dp[value] = std::min(dp[value], dp[value - coin] + 1);
        }
    }

    return dp[amount] == inf ? -1 : dp[amount];
}
```

## Original examples

```
Input: coins = [1, 2, 5], amount = 11
Output: 3
Explanation: 11 = 5 + 5 + 1. We need 3 coins to make up the amount 11.
```

```
Input: coins = [2, 5], amount = 3
Output: -1
Explanation: It's not possible to make amount 3 with coins 2 and 5. Since we can't combine the coin 2 and 5 to make the amount 3, the output is -1.
```

## Edge cases to rehearse

Amount zero; no denominations; impossible amount; repeated denominations; coin larger than amount; invalid non-positive coin.

## Active recall

- Why does the amount loop run forward? Give a coin set where largest-first greedy fails.
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
