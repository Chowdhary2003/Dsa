# Pattern Map

Use the constraints and the required output to select the technique. The pattern names below are more useful than memorizing problem titles.

| Signal in the problem | Pattern | Core move | Repository examples |
|---|---|---|---|
| Every window has the same length | Fixed-size sliding window | Add incoming item; remove outgoing item | [Distinct count](./01-fixed-window/Count%20Distinct%20Element%20in%20Every%20K%20Size%20Window.md), [Anagram search](./01-fixed-window/Search%20for%20Anagram%20Substring.md) |
| Pick k items from left/right ends | Complement window | Optimize the contiguous block left unchosen | [Maximum card points](./01-fixed-window/Maximum%20Points%20You%20Can%20Obtain%20from%20Cards.md) |
| Longest / shortest substring under a condition | Variable-size window | Expand right; shrink left when invalid or while still valid | [Longest unique substring](./02-variable-window/Longest%20Substring%20Without%20Repeating%20Characters.md), [Minimum window](./02-variable-window/Minimum%20Window%20Substring.md) |
| Count subarrays with an exact additive property | Prefix sum + frequency | Count earlier prefix states that complete the target | [Binary subarrays](./03-counting-subarrays/Binary%20Subarrays%20With%20Sum.md), [Nice subarrays](./03-counting-subarrays/Count%20Number%20of%20Nice%20Subarrays.md) |
| Count exactly k distinct values | Difference of at-most counts | atMost(k) - atMost(k-1) | [K different integers](./03-counting-subarrays/Subarrays%20with%20K%20Different%20Integers.md) |
| Maximum/minimum in every moving window | Monotonic deque | Remove expired indices and dominated values | [Sliding maximum](./04-monotonic-deque/Sliding%20Maximum.md) |
| Need insertion/removal at both ends | Deque / circular buffer | Maintain front/rear with wraparound | [Implement deque](./05-deque-data-structure/Implement%20Deque.md) |

## Decision checklist

1. **Is the window length fixed?** Use a fixed-size window.
2. **Does the boundary move until a constraint becomes valid?** Use a variable-size window.
3. **Are you counting subarrays with a target sum or transformed count?** Consider prefix frequencies.
4. **Is the requirement exactly k?** Check whether an at-most difference applies.
5. **Do you need a moving-window extreme?** Consider a monotonic deque of indices.

## Important distinctions

- **Longest valid window:** expand and shrink until valid; update the best length.
- **Shortest window satisfying a condition:** once valid, update and keep shrinking.
- **Count valid windows:** determine how many starts or ends become valid at once; do not just increment by one unless justified.
- **Monotonic deque:** it is not a normal queue of values; indices are needed to detect expiry.
