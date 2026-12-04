# Problem Index

Use this as the single catalogue. The linked problem notes contain explanations, C++17 code, edge cases, and recall prompts.

## Activity selection

| Problem | Main pattern |
|---|---|
| [Non-overlapping Intervals](./01-Activity-Selection/Non-overlapping%20Intervals.md) | Interval scheduling / greedy by earliest finish |
| [N Meetings in One Room](./01-Activity-Selection/N%20meetings%20in%20one%20room.md) | Activity selection / earliest finish time |
| [Maximum Activities](./01-Activity-Selection/Maximum%20activities.md) | Activity selection / earliest finish time |

## Interval processing

| Problem | Main pattern |
|---|---|
| [Insert Interval](./02-Interval-Processing/Insert%20Interval.md) | Linear interval merge |
| [Merge Intervals](./02-Interval-Processing/Merge%20Intervals.md) | Sort + linear interval merge |

## Jump and circular-route problems

| Problem | Main pattern |
|---|---|
| [Gas Station / Circular Tour](./03-Jump-and-Circular-Route/Gas%20Tank.md) | Greedy reset / circular route |
| [Jump Game](./03-Jump-and-Circular-Route/Jump%20Game.md) | Greedy reachability / maintain farthest frontier |
| [Jump Game II](./03-Jump-and-Circular-Route/Jump%20Game%20II.md) | Greedy minimum jumps / BFS-like range expansion |

## Scheduling and deadlines

| Problem | Main pattern |
|---|---|
| [Job Sequencing with Deadlines](./04-Scheduling-and-Deadlines/Job%20sequencing%20Problem.md) | Greedy by profit + Disjoint Set Union for latest free slot |
| [Minimum Railway Platforms](./04-Scheduling-and-Deadlines/Minimum%20number%20of%20platforms%20required%20for%20a%20railway.md) | Sweep line / two sorted event arrays |

## Allocation and resource management

| Problem | Main pattern |
|---|---|
| [Candy](./05-Allocation-and-Resources/Candy.md) | Two directional greedy passes |
| [Lemonade Change](./05-Allocation-and-Resources/Lemonade%20Change.md) | Greedy change-making with scarce denominations |
| [Fractional Knapsack](./05-Allocation-and-Resources/Fractional%20Knapsack.md) | Greedy by value-to-weight ratio |
| [Assign Cookies](./05-Allocation-and-Resources/Assign%20Cookies.md) | Two pointers after sorting |

## Greedy validation and settlement

| Problem | Main pattern |
|---|---|
| [Valid Parenthesis String](./06-Greedy-Validation-and-Settlement/Valid%20Parenthesis%20String.md) | Greedy range of possible open-parenthesis counts |
| [Minimum Cash Flow](./06-Greedy-Validation-and-Settlement/Minimum%20cash%20flow.md) | Greedy settlement of debtors and creditors |

## Related, but not greedy

| Problem | Main pattern |
|---|---|
| [Next Greater Number (Next Permutation)](./90-Related-Not-Greedy/Find%20Next%20Greater%20Number.md) | Permutation / lexicographic successor — not greedy |
| [Coin Change (Minimum Coins)](./90-Related-Not-Greedy/Minimum%20coins.md) | Unbounded dynamic programming — not a greedy solution |

## Pattern overlap notes

- **N Meetings**, **Maximum Activities**, and **Non-overlapping Intervals** share earliest-finish-time reasoning. The exact endpoint comparison differs by source formulation; see each note.
- **Insert Interval** assumes the input is already sorted and non-overlapping. **Merge Intervals** accepts arbitrary interval order.
- **Jump Game** asks reachability; **Jump Game II** asks for the minimum number of jumps.
- **Minimum Coins** is dynamic programming, not greedy. **Next Greater Number** is next permutation, not greedy. Both are kept as adjacent revision topics, outside the core greedy path.
