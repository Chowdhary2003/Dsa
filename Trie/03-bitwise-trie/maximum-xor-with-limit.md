# Maximum XOR With an Element From Array

**Pattern:** Binary Trie · offline queries · sorting by limit  
**Difficulty:** Advanced  
**Solution:** [`maximum_xor_with_limit.hpp`](../../solutions/bitwise-trie/maximum_xor_with_limit.hpp)

## Problem

Given non-negative `nums` and queries `{x, limit}`, return for each query the maximum `x XOR value` over values in `nums` that are at most `limit`. Return `-1` when no value is eligible.

## Core idea

A Binary Trie greedily prefers the opposite bit at each position because that produces a `1` in the XOR result.

The query constraint `value <= limit` is handled offline:

1. Sort `nums`.
2. Sort queries by `limit`, retaining each query's original index.
3. Before answering a query, insert every number with `nums[i] <= limit`.
4. Query the Binary Trie for maximum XOR.
5. Store the result at the query's original index.

This ensures the Trie contains exactly the values allowed by the current limit.

## Example

`nums = [0, 1, 2, 3, 4]`  
`queries = [[3, 1], [1, 3], [5, 6]]`

Output: `[3, 3, 7]`.

For the first query, only `0` and `1` are eligible; `3 XOR 0 = 3` is optimal.

## Complexity

Let `N = nums.size()`, `Q = queries.size()`, and `B = 31` bits.

- Sorting: `O(N log N + Q log Q)`.
- Trie insertion and query: `O(B(N + Q))`.
- Trie storage: `O(BN)` nodes in the worst case.
- Answer storage: `O(Q)`.

## Pitfalls to remember

- Insert values while `nums[i] <= limit`, not `< limit`.
- Preserve each query's original index before sorting.
- Return `-1` if no number has been inserted yet.
- The API takes `nums` by value, so sorting does not mutate the caller's vector.
- The implementation uses bits `30..0` for non-negative signed 32-bit integers and avoids `1 << 31`.
- Validate every query has exactly two values: `{x, limit}`.

## Active-recall prompts

1. Why sort queries by their limit?
2. What invariant does the Trie maintain before each query is answered?
3. Why must the original query index be stored?
4. What is the difference between this problem and the unconstrained maximum-XOR pair problem?
