# Greedy Algorithms — Problem Atlas

A GitHub-native index for scanning the collection by topic, pattern, and main decision. Open a problem link for its full explanation, correctness argument, C++17 implementation, edge cases, and revision checklist.

**Current collection:** 16 greedy problems · 6 greedy topics · 2 related problems that are not greedy.

## Topic map

| Topic | Problems | Main pattern | Open folder |
|---|---:|---|---|
| 01 · Activity Selection | 3 | Choose the earliest finish; avoid overlap | [Open](./01-Activity-Selection/) |
| 02 · Interval Processing | 2 | Insert, merge, and combine intervals | [Open](./02-Interval-Processing/) |
| 03 · Jump and Circular Route | 3 | Track reachability, jump ranges, or fuel | [Open](./03-Jump-and-Circular-Route/) |
| 04 · Scheduling and Deadlines | 2 | Use deadlines, profit, and simultaneous events | [Open](./04-Scheduling-and-Deadlines/) |
| 05 · Allocation and Resources | 4 | Assign limited resources with a greedy order | [Open](./05-Allocation-and-Resources/) |
| 06 · Greedy Validation and Settlement | 2 | Maintain valid ranges or settle balances | [Open](./06-Greedy-Validation-and-Settlement/) |
| 90 · Related, Not Greedy | 2 | Nearby patterns that need a different technique | [Open](./90-Related-Not-Greedy/) |

## Problem index

Each topic is collapsed by default to keep this page compact. Expand only the area you are studying. The pattern, key decision, and complexity are summarized so you can compare problems without opening every note.

<details>
<summary><strong>01 · Activity Selection</strong> — 3 problems</summary>

| Problem | Pattern | Key decision | Complexity |
|---|---|---|---|
| [Maximum Activities](<./01-Activity-Selection/Maximum%20activities.md>) | Earliest-finish activity selection | Sort by finish; accept when `start >= lastFinish`. | `O(n log n)` time · `O(n)` auxiliary |
| [N Meetings in One Room](<./01-Activity-Selection/N%20meetings%20in%20one%20room.md>) | Earliest-finish activity selection | Sort by finish; accept only when `start > lastEnd`. | `O(n log n)` time · `O(n)` auxiliary |
| [Non-overlapping Intervals](<./01-Activity-Selection/Non-overlapping%20Intervals.md>) | Interval scheduling | Keep earliest finish; remove an interval that overlaps it. | `O(n log n)` time · `O(log n)` sort stack |

</details>

<details>
<summary><strong>02 · Interval Processing</strong> — 2 problems</summary>

| Problem | Pattern | Key decision | Complexity |
|---|---|---|---|
| [Insert Interval](<./02-Interval-Processing/Insert%20Interval.md>) | Linear interval merge | Append intervals before the new one, merge overlaps, append the rest. | `O(n)` time · `O(n)` output |
| [Merge Intervals](<./02-Interval-Processing/Merge%20Intervals.md>) | Sort + linear merge | Sort by start; extend the last merged interval or append a new one. | `O(n log n)` time · `O(n)` output |

</details>

<details>
<summary><strong>03 · Jump and Circular Route</strong> — 3 problems</summary>

| Problem | Pattern | Key decision | Complexity |
|---|---|---|---|
| [Gas Station / Circular Tour](<./03-Jump-and-Circular-Route/Gas%20Tank.md>) | Greedy reset | Reset the candidate start when the current fuel tank becomes negative. | `O(n)` time · `O(1)` space |
| [Jump Game II](<./03-Jump-and-Circular-Route/Jump%20Game%20II.md>) | Minimum jumps / range expansion | Scan the current jump range; commit a jump at its boundary. | `O(n)` time · `O(1)` space |
| [Jump Game](<./03-Jump-and-Circular-Route/Jump%20Game.md>) | Reachability frontier | Track the farthest reachable index; fail if the scan passes it. | `O(n)` time · `O(1)` space |

</details>

<details>
<summary><strong>04 · Scheduling and Deadlines</strong> — 2 problems</summary>

| Problem | Pattern | Key decision | Complexity |
|---|---|---|---|
| [Job Sequencing with Deadlines](<./04-Scheduling-and-Deadlines/Job%20sequencing%20Problem.md>) | Profit sort + DSU | Process highest profit first; place each job in the latest free slot. | `O(n log n + n α(n))` time · `O(n)` space |
| [Minimum Railway Platforms](<./04-Scheduling-and-Deadlines/Minimum%20number%20of%20platforms%20required%20for%20a%20railway.md>) | Sweep line / sorted events | Compare the next arrival with the earliest departure; track peak overlap. | `O(n log n)` time · `O(n)` auxiliary |

</details>

<details>
<summary><strong>05 · Allocation and Resources</strong> — 4 problems</summary>

| Problem | Pattern | Key decision | Complexity |
|---|---|---|---|
| [Assign Cookies](<./05-Allocation-and-Resources/Assign%20Cookies.md>) | Two pointers after sorting | Satisfy the least-greedy child with the smallest adequate cookie. | `O(n log n + m log m)` time |
| [Candy](<./05-Allocation-and-Resources/Candy.md>) | Two directional passes | Enforce left-neighbor then right-neighbor constraints. | `O(n)` time · `O(n)` space |
| [Fractional Knapsack](<./05-Allocation-and-Resources/Fractional%20Knapsack.md>) | Value-to-weight ratio | Take items in descending ratio; take a fraction when capacity runs out. | `O(n log n)` time · `O(n)` auxiliary |
| [Lemonade Change](<./05-Allocation-and-Resources/Lemonade%20Change.md>) | Scarce-denomination change | Preserve flexible $5 bills; prefer `$10 + $5` over `3 × $5` for $20 change. | `O(n)` time · `O(1)` space |

</details>

<details>
<summary><strong>06 · Greedy Validation and Settlement</strong> — 2 problems</summary>

| Problem | Pattern | Key decision | Complexity |
|---|---|---|---|
| [Minimum Cash Flow](<./06-Greedy-Validation-and-Settlement/Minimum%20cash%20flow.md>) | Debtor-creditor settlement | Match the most negative and most positive balances by the smaller amount. | `O(n² + n log n)` time · `O(n)` space |
| [Valid Parenthesis String](<./06-Greedy-Validation-and-Settlement/Valid%20Parenthesis%20String.md>) | Range of open-parenthesis counts | Maintain minimum and maximum possible unmatched opens. | `O(n)` time · `O(1)` space |

</details>

<details>
<summary><strong>90 · Related, Not Greedy</strong> — 2 problems</summary>

| Problem | Actual technique | Key decision | Complexity |
|---|---|---|---|
| [Next Greater Number (Next Permutation)](<./90-Related-Not-Greedy/Find%20Next%20Greater%20Number.md>) | Lexicographic next permutation | Find the rightmost ascent, swap with its successor, reverse the suffix. | `O(n)` time · `O(n)` for the mutable string |
| [Coin Change (Minimum Coins)](<./90-Related-Not-Greedy/Minimum%20coins.md>) | Unbounded dynamic programming | Build `dp[x]` from every possible final coin; iterate amounts forward. | `O(amount × coinCount)` time · `O(amount)` space |

</details>

## Quick distinctions worth remembering

- **Maximum Activities** allows `start >= lastFinish`; **N Meetings in One Room** uses the strict rule `start > lastEnd`. Follow the endpoint convention in the specific problem.
- **Non-overlapping Intervals** explicitly treats touching endpoints as non-overlapping.
- **Jump Game** asks whether the end is reachable; **Jump Game II** asks for the minimum number of jumps.
- **Coin Change (Minimum Coins)** is dynamic programming, not a generally valid largest-coin-first greedy method. The related folder keeps it separate from the greedy set.

## How to use this in GitHub

1. Open this `README.md` to scan the full collection by topic. Expand a topic only when you need its problem list.
2. Open any problem link for the full study note. Use that note's revision checklist to track your own mastery.
3. To add a problem, create its Markdown note in the matching topic folder and add one row to that topic's table above. Keep the root index as the single collection-wide landing page.
4. If one topic becomes very large, split it into subtopic folders and link those folders from its topic section rather than turning the root page into an endless list.

**No tooling is required:** this index uses ordinary Markdown, relative links, and GitHub's built-in collapsible sections. You can view and edit it entirely in the GitHub web interface.
