# Merge Intervals

> **Pattern:** Sort + linear interval merge

## Problem / source context

Given an array of intervals where intervals[i] = [starti, endi], merge all overlapping intervals, and return an array of the non-overlapping intervals that cover all the intervals in the input.

## Core idea

Sort intervals by start. Append a new interval when it begins after the end of the last merged interval; otherwise extend the last merged end to the maximum.

## Greedy choice and correctness

After sorting, every interval that can overlap the current merged interval appears next. Merging it into the last result preserves the union of all intervals processed so far.

## Complexity

Time O(n log n); output space O(n), plus sorting stack. The implementation sorts a local copy, so the input is preserved.

## Pitfalls and assumptions

The source examples treat [1,4] and [4,5] as overlapping, so the no-overlap test is previousEnd < nextStart. This note uses a by-value parameter to avoid mutating caller data.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

std::vector<std::vector<int>> mergeIntervals(
    std::vector<std::vector<int>> intervals) {
    if (intervals.empty()) return {};

    std::sort(intervals.begin(), intervals.end());

    std::vector<std::vector<int>> merged;
    merged.reserve(intervals.size());

    for (const auto& interval : intervals) {
        if (merged.empty() || merged.back()[1] < interval[0]) {
            merged.push_back(interval);
        } else {
            merged.back()[1] = std::max(merged.back()[1], interval[1]);
        }
    }
    return merged;
}
```

## Original examples

```
Input: intervals = [[1,3],[2,6],[8,10],[15,18]]
Output: [[1,6],[8,10],[15,18]]
Explanation: Since intervals [1,3] and [2,6] overlap, merge them into [1,6].
```

```
Input: intervals = [[1,4],[4,5]]
Output: [[1,5]]
Explanation: Intervals [1,4] and [4,5] are considered overlapping.
```

## Edge cases to rehearse

Empty list; one interval; disjoint intervals; fully nested intervals; duplicates; touching endpoints.

## Active recall

- Why does sorting by start make one-pass merging possible? What boundary condition handles touching endpoints?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
