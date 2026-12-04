# Dynamic Programming Learning Roadmap

This roadmap uses the 72 notes in this repository. Follow the sequence below; do not try to memorize all recurrences at once.

## Phase 1 — Learn to define a state

Start with **Climbing Stairs**, **House Robber**, and **Frog Jump**. For each problem, write down:

1. What does `dp[state]` mean in one sentence?
2. What are the smallest valid states (base cases)?
3. Which earlier states can lead to the current state?
4. In what order can states be computed?
5. Which values must remain stored after each transition?

Then practice **Count Binary Strings With No Consecutive 1s**, **House Robber II**, and **Partition Array for Maximum Sum**.

## Phase 2 — Learn capacity and sum states

Work through **0 - 1 Knapsack Problem**, **Subset Sum Equal To K**, **Partition Equal Subset Sum**, **Coin Change**, and **Knapsack with Duplicate Items**.

Pay special attention to the item loop direction:

- 0/1 choice: process capacity/sum in descending order when using a one-dimensional array, so an item is not reused in the same iteration.
- Unbounded choice: process capacity/sum in ascending order when reuse is allowed.

Continue with **Target Sum**, **Partition Array Into Two Arrays to Minimize Sum Difference**, **Ways To Make Coin Change**, and **Rod cutting**.

## Phase 3 — Learn sequence and subsequence states

Study **Longest Increasing Subsequence**, then **Number of Longest Increasing Subsequence**, **Maximum Sum Increasing Subsequence**, **Largest Divisible Subset**, **Longest String Chain**, **Russian Doll Envelopes**, **Building Bridges**, and **Box Stacking**.

Ask whether the state describes a prefix, an ending element, or a predecessor relation. Identify how sorting changes the ordering constraints.

## Phase 4 — Learn string DP

Use **Longest Common Subsequence** as the base pattern. Then study **Edit Distance**, **Delete Operation for Two Strings**, **Distinct Subsequences**, **Shortest Common Supersequence**, and **Interleaving Two Strings**.

For matching problems, compare **Wildcard Matching** and **Regular Expression Matching**. For segmentation, use **Word Break**. For palindromes, compare **Longest Palindromic Subsequence** with the palindrome insertion/deletion notes.

## Phase 5 — Learn grid and matrix DP

Start with **Unique Paths**, **Unique Paths II**, **Minimum Path Sum**, and **Triangle**. Then study **Minimum Falling Path Sum**, **Count Square Submatrices with All Ones**, **Maximal Rectangle**, **Cherry Pickup**, and **Cherry Pickup II**.

Make the state dimensions explicit. Multi-agent problems may require more than row and column.

## Phase 6 — Learn interval DP

Start with **Matrix Chain Multiplication**. Use its interval structure to understand **Burst Balloons**, **Minimum Cost to Cut a Stick**, **Optimal binary search tree**, and **Palindrome Partitioning**.

For each interval, ask: what is the last operation, split point, or chosen root? Fill shorter intervals before longer ones.

## Phase 7 — Learn state machines and optimization variants

Study the stock problems in order: single transaction, unlimited transactions, at most two, at most `k`, cooldown, and transaction fee. Name each state in plain English before writing its transition.

## Phase 8 — Revisit the adjacent algorithms

The final category intentionally includes nearby problems that are not all DP: greedy selection, scheduling, BFS, and recursive parsing. Learn to identify when a different technique is the better fit instead of forcing every problem into DP.

## Exit criteria

You are ready to move on from a problem when you can, without looking:

- state the DP state and recurrence;
- explain the base cases;
- derive time and auxiliary space complexity;
- identify whether and how space can be compressed;
- solve one changed example and one edge case;
- reproduce the implementation after a delay.
