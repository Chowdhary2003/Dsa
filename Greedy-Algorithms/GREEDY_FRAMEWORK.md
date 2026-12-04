# The Greedy Framework

Greedy algorithms build a solution by repeatedly taking a locally best choice. The difficult part is not writing the loop; it is proving that the local choice is safe.

## Five questions before coding

1. **What is being optimized?** Count, total value, minimum cost, reachability, or feasibility?
2. **What is the candidate choice?** Earliest finish, highest value density, least-greedy child, largest reachable frontier, or another locally best option?
3. **What information makes the choice safe?** Sorting, a maintained frontier, a balance, or a monotonic invariant?
4. **Can the choice be exchanged into an optimal solution?** If not, look for a counterexample.
5. **What state remains after committing the choice?** Update it so the invariant stays true.

## Common proof forms

### 1. Exchange argument

Show that any optimal solution can be changed to include the greedy choice without making it worse.

Typical notes: activity selection, non-overlapping intervals, fractional knapsack, job sequencing.

### 2. Invariant / frontier argument

Define exactly what the tracked state means after each iteration.

Typical notes: Jump Game, Jump Game II, gas station, valid parenthesis string.

### 3. Sorting + sweep argument

Sort events or endpoints so the next local decision is globally meaningful.

Typical notes: interval merging, railway platforms, meeting selection.

## Greedy is not a synonym for “sort and take”

A local choice can fail when an early decision blocks a better combination later. The classic coin-change counterexample:

- Denominations: 1, 3, 4
- Amount: 6
- Largest-first greedy: 4 + 1 + 1 (3 coins)
- Better answer: 3 + 3 (2 coins)

That is why `Minimum coins.md` is kept under `90-Related-Not-Greedy/` and uses dynamic programming.

## Pattern-specific proof checklist

| Pattern | State / choice | Proof focus |
|---|---|---|
| Earliest finish | Last selected finish time | Exchange the first selected activity |
| Interval merge | End of last merged interval | Sorted order means only the last interval can overlap |
| Reachability frontier | Farthest reachable index | Every index before the frontier is reachable |
| Minimum jumps | Current range and next farthest range | Each range corresponds to one more jump |
| Gas station | Total balance and current tank | A failed segment eliminates all starts inside it |
| Value density | Value per unit weight | Exchange lower-density weight for higher-density weight |
| Deadline scheduling | Latest available slot | Preserve earlier slots for tighter deadlines |
| Two-pointer matching | Smallest remaining requirement and resource | Avoid wasting a larger resource on an easier requirement |
| Parenthesis range | Minimum/maximum unmatched opens | Every feasible count remains inside the range |

## When greedy feels suspicious

- The answer depends on combinations that cannot be ordered by one stable local criterion.
- A choice that looks best now can create an unavoidable loss later.
- The input has arbitrary denominations, weights, or constraints and no exchange argument is apparent.
- Your proof only describes examples, not all possible inputs.

When in doubt, try to construct the smallest counterexample before implementing the greedy rule.
