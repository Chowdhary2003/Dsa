# Insert Interval

> **Pattern:** Linear interval merge

## Problem / source context

You are given an array of non-overlapping intervals intervals where intervals[i] = [starti, endi] represent the start and the end of the ith interval and intervals is sorted in ascending order by starti. You are also given an interval newInterval = [start, end] that represents the start and end of another interval.

Insert newInterval into intervals such that intervals is still sorted in ascending order by starti and intervals still does not have any overlapping intervals (merge overlapping intervals if necessary).

Return intervals after the insertion.

## Core idea

Because the existing intervals are sorted and non-overlapping, append intervals ending before the new interval, merge all intervals that overlap it, then append the rest.

## Greedy choice and correctness

The sorted order partitions intervals into three consecutive groups: strictly before, overlapping, and strictly after the new interval. Only the middle group can affect the new interval's boundaries.

## Complexity

Time O(n); output space O(n).

## Pitfalls and assumptions

The source problem treats touching endpoints as overlapping (interval start <= newEnd). The upgraded function takes newInterval by value so it does not mutate the caller's interval. Existing intervals are assumed sorted and pairwise non-overlapping.

## C++17 implementation

```cpp
#include <algorithm>
#include <utility>
#include <vector>

std::vector<std::vector<int>> insertInterval(
    const std::vector<std::vector<int>>& intervals,
    std::vector<int> newInterval) {

    std::vector<std::vector<int>> result;
    std::size_t i = 0;
    const std::size_t n = intervals.size();

    // Intervals strictly before the inserted interval.
    while (i < n && intervals[i][1] < newInterval[0]) {
        result.push_back(intervals[i++]);
    }

    // Merge all intervals that overlap or touch the new interval.
    while (i < n && intervals[i][0] <= newInterval[1]) {
        newInterval[0] = std::min(newInterval[0], intervals[i][0]);
        newInterval[1] = std::max(newInterval[1], intervals[i][1]);
        ++i;
    }
    result.push_back(std::move(newInterval));

    // Remaining intervals are strictly after the merged interval.
    while (i < n) {
        result.push_back(intervals[i++]);
    }

    return result;
}
```

## Original examples

```
Input: intervals = [[1,3],[6,9]], newInterval = [2,5]
Output: [[1,5],[6,9]]
```

```
Input: intervals = [[1,2],[3,5],[6,7],[8,10],[12,16]], newInterval = [4,8]
Output: [[1,2],[3,10],[12,16]]
Explanation: Because the new interval [4,8] overlaps with [3,5],[6,7],[8,10].
```

## Edge cases to rehearse

Empty intervals; new interval before all; after all; contained by one interval; spans several intervals; equality at an endpoint.

## Active recall

- Why are only three linear scans needed? Which comparisons decide whether an interval touches or overlaps?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
