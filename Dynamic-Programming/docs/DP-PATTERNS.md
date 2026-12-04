# DP Patterns — Quick Reference

## The five questions behind a DP solution

1. **State:** What exact subproblem does each state represent?
2. **Transition:** Which smaller states can produce it?
3. **Base cases:** What is known without making a choice?
4. **Evaluation order:** What dependencies must be computed first?
5. **Answer and storage:** Which state is the answer, and which values must be retained?

## Common families

| Family | Typical state | Typical transition shape | Repository examples |
|---|---|---|---|
| 1D / prefix DP | `dp[i]`: best/count for prefix ending at `i` | Combine a few previous positions or try a segment length | Climbing Stairs, House Robber, Partition Array for Maximum Sum |
| 0/1 knapsack | `dp[s]`: reachable/best value for sum or capacity `s` | Skip item or take it once | 0 - 1 Knapsack, Subset Sum, Partition Equal Subset Sum |
| Unbounded knapsack | `dp[s]`: answer when choices may repeat | Reuse current item while advancing the sum | Coin Change, Ways To Make Coin Change, Rod cutting |
| LIS / predecessor DP | `dp[i]`: best sequence ending at item `i` | Try each compatible earlier item `j` | LIS, Largest Divisible Subset, Box Stacking |
| Two-string DP | `dp[i][j]`: answer for two prefixes | Match characters or choose one of neighboring prefix states | LCS, Edit Distance, Distinct Subsequences |
| Grid DP | `dp[r][c]`: answer from/to a cell | Combine valid neighboring cells | Unique Paths, Minimum Path Sum, Triangle |
| Multi-agent grid DP | `dp[r][c1][c2]`: answer for two positions on a row | Enumerate joint moves | Cherry Pickup II |
| Interval DP | `dp[l][r]`: answer for a range | Try the last split, operation, or root | Matrix Chain, Burst Balloons, Optimal BST |
| Stock state machine | `dp[day][state]`: best value for a trading state | Hold, buy, sell, wait, or complete a transaction | Stock I–IV, Cooldown, Fee |

## Loop direction: the important knapsack distinction

For a one-dimensional sum/capacity DP:

- **0/1 item:** iterate downward so the current item cannot feed another state in the same pass.
- **Unlimited item:** iterate upward so the current item can be reused.

This rule depends on the exact recurrence and iteration design; always verify it against the state definition.

## How to recognize interval DP

Look for a problem whose answer is defined over a contiguous range `[l, r]`, where choosing a split point, final operation, or root divides the range into smaller ranges. Iterate by increasing interval length.

## Space optimization checklist

Before compressing a table, identify which earlier rows, columns, or states are still needed. Compression is safe only when the update order preserves those dependencies. In-place updates can silently change a 0/1 recurrence into an unbounded one.

## When not to force DP

Greedy algorithms, BFS, sorting + binary search, stacks, and parsing can appear beside DP topics. Choose a method because its correctness argument matches the problem, not because the repository folder says “DP”.
