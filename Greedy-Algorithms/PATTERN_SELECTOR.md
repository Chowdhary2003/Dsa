# Pattern Selector

Use the wording and constraints to choose a starting pattern. This is a guide, not a substitute for proving the choice.

| Problem clue | First pattern to consider | Repository examples |
|---|---|---|
| Choose the maximum number of compatible tasks | Sort by earliest finish | N Meetings, Maximum Activities |
| Remove the fewest intervals to eliminate overlap | Keep earliest-finishing intervals | Non-overlapping Intervals |
| Combine overlapping ranges | Sort by start and merge | Merge Intervals |
| Insert into already sorted disjoint ranges | Three-phase linear scan | Insert Interval |
| Can the final array index be reached? | Maintain farthest reachable index | Jump Game |
| Minimum jumps to reach the end | Expand index ranges like BFS layers | Jump Game II |
| Circular route with gain/cost per station | Reset after negative running balance | Gas Station |
| Maximize value when fractions are allowed | Sort by value/weight | Fractional Knapsack |
| Match small resources to minimum requirements | Sort + two pointers | Assign Cookies |
| Allocate values under neighbour constraints | Left/right passes | Candy |
| Give change while serving a sequence | Track bill counts; conserve flexible bills | Lemonade Change |
| Schedule unit jobs before deadlines | Descending profit + latest free slot | Job Sequencing |
| Need capacity for overlapping arrivals | Sorted event sweep | Railway Platforms |
| `*` can be open, close, or empty | Track min/max possible opens | Valid Parenthesis String |
| Settle a transfer matrix by net balances | Match debtors and creditors | Minimum Cash Flow |

## Two nearby patterns that are not greedy

| Clue | Use | Repository note |
|---|---|---|
| Minimum number of unlimited coins for a target amount | Unbounded dynamic programming | [Coin Change](./90-Related-Not-Greedy/Minimum%20coins.md) |
| Next greater rearrangement of digits | Next permutation | [Next Greater Number](./90-Related-Not-Greedy/Find%20Next%20Greater%20Number.md) |

## Fast decision questions

- Is there a single choice that can be proved safe by an exchange argument?
- Does sorting make future candidates appear in the order needed?
- Can a compact state summarize all relevant past choices?
- Can a small counterexample disprove the proposed local rule?

If the last answer is yes, do not force a greedy solution. Reconsider the state or use dynamic programming.
