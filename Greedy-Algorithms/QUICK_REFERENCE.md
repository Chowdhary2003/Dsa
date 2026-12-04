# Greedy Quick Reference

Use this page for fast pattern recall. Read the linked note for the assumptions and proof, especially where endpoint conventions differ.

| Problem | Pattern / key state | Time | Auxiliary space |
|---|---|---:|---:|
| [N Meetings](./01-Activity-Selection/N%20meetings%20in%20one%20room.md) | Earliest finish; last selected end | O(n log n) | O(n) |
| [Maximum Activities](./01-Activity-Selection/Maximum%20activities.md) | Earliest finish; last selected end | O(n log n) | O(n) |
| [Non-overlapping Intervals](./01-Activity-Selection/Non-overlapping%20Intervals.md) | Keep earliest finish; count removals | O(n log n) | O(log n) sort stack |
| [Merge Intervals](./02-Interval-Processing/Merge%20Intervals.md) | Sort by start; last merged end | O(n log n) | O(n) |
| [Insert Interval](./02-Interval-Processing/Insert%20Interval.md) | Before / overlap / after scans | O(n) | O(n) |
| [Jump Game](./03-Jump-and-Circular-Route/Jump%20Game.md) | Farthest reachable index | O(n) | O(1) |
| [Jump Game II](./03-Jump-and-Circular-Route/Jump%20Game%20II.md) | Current range / next farthest range | O(n) | O(1) |
| [Gas Station](./03-Jump-and-Circular-Route/Gas%20Tank.md) | Total balance / current tank / candidate start | O(n) | O(1) |
| [Job Sequencing](./04-Scheduling-and-Deadlines/Job%20sequencing%20Problem.md) | Descending profit + DSU latest free slot | O(n log n + n α(n)) | O(n) |
| [Railway Platforms](./04-Scheduling-and-Deadlines/Minimum%20number%20of%20platforms%20required%20for%20a%20railway.md) | Sorted arrival/departure sweep | O(n log n) | O(n) |
| [Assign Cookies](./05-Allocation-and-Resources/Assign%20Cookies.md) | Sorted two-pointer matching | O(n log n + m log m) | O(log n + log m) sort stack |
| [Fractional Knapsack](./05-Allocation-and-Resources/Fractional%20Knapsack.md) | Descending value/weight | O(n log n) | O(n) |
| [Candy](./05-Allocation-and-Resources/Candy.md) | Left-to-right + right-to-left | O(n) | O(n) |
| [Lemonade Change](./05-Allocation-and-Resources/Lemonade%20Change.md) | Bill counts; preserve flexible $5 bills | O(n) | O(1) |
| [Valid Parenthesis String](./06-Greedy-Validation-and-Settlement/Valid%20Parenthesis%20String.md) | Range [low, high] of open counts | O(n) | O(1) |
| [Minimum Cash Flow](./06-Greedy-Validation-and-Settlement/Minimum%20cash%20flow.md) | Sorted net balances | O(n² + n log n) | O(n) |
| [Coin Change](./90-Related-Not-Greedy/Minimum%20coins.md) | Unbounded DP table | O(amount × coins) | O(amount) |
| [Next Greater Number](./90-Related-Not-Greedy/Find%20Next%20Greater%20Number.md) | Next permutation pivot/successor | O(n) | O(n) string copy |

## Boundary reminders

- **Meeting selection:** the N Meetings note uses `start > lastEnd`; Maximum Activities uses `start >= lastFinish`.
- **Interval merging:** Merge Intervals and Insert Interval merge touching endpoints (`previousEnd == nextStart`).
- **Railway platforms:** equal arrival/departure times require a new platform in this source formulation, so arrivals are processed first.
- **Fractional Knapsack:** value density is valid because fractions are allowed; not a 0/1 knapsack rule.
- **Coin Change:** largest-denomination-first greedy is not generally optimal.
