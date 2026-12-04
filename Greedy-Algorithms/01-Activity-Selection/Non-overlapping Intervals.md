# Non-overlapping Intervals

> **Pattern:** Interval scheduling / greedy by earliest finish

## Problem / source context

Given an array of intervals intervals where intervals[i] = [starti, endi], return the minimum number of intervals you need to remove to make the rest of the intervals non-overlapping.

Note that intervals which only touch at a point are non-overlapping. For example, [1, 2] and [2, 3] are non-overlapping.

## Core idea

Sort intervals by increasing end time. Keep the interval that finishes first; for each later interval, keep it if it starts at or after the last kept end. Otherwise remove it.

## Greedy choice and correctness

Among all intervals that can be chosen first, the one with the earliest finish leaves at least as much room for every later interval. Replacing a later-finishing first choice with the earliest-finishing one cannot reduce the number of intervals that can be kept.

## Complexity

Time O(n log n) for sorting; scan O(n). Auxiliary space O(log n) for typical std::sort stack; the algorithm itself uses O(1).

## Pitfalls and assumptions

The source problem explicitly says touching intervals are non-overlapping, so the conflict check is start < lastEnd (not <=). Sorting mutates the input in this implementation.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

int eraseOverlapIntervals(std::vector<std::vector<int>>& intervals) {
    if (intervals.empty()) return 0;

    std::sort(intervals.begin(), intervals.end(),
              [](const auto& a, const auto& b) {
                  if (a[1] != b[1]) return a[1] < b[1];
                  return a[0] < b[0];
              });

    int removals = 0;
    int lastEnd = intervals.front()[1];

    for (std::size_t i = 1; i < intervals.size(); ++i) {
        if (intervals[i][0] < lastEnd) {
            ++removals; // Keep the earlier-ending interval.
        } else {
            lastEnd = intervals[i][1];
        }
    }
    return removals;
}
```

## Original examples

```
Input: intervals = [[1,2],[2,3],[3,4],[1,3]]
Output: 1
Explanation: [1,3] can be removed and the rest of the intervals are non-overlapping.
```

```
Input: intervals = [[1,2],[1,2],[1,2]]
Output: 2
Explanation: You need to remove two [1,2] to make the rest of the intervals non-overlapping.
```

```
Input: intervals = [[1,2],[2,3]]
Output: 0
Explanation: You don't need to remove any of the intervals since they're already non-overlapping.
```

## Edge cases to rehearse

Empty input; one interval; duplicate intervals; [1,2] with [2,3]; nested intervals such as [1,10], [2,3], [3,4].

## Active recall

- Why is sorting by end time stronger than sorting by start time? What changes if touching intervals count as overlapping?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
