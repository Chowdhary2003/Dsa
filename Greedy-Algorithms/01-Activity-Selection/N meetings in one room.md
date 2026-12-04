# N Meetings in One Room

> **Pattern:** Activity selection / earliest finish time

## Problem / source context

Given one meeting room and N meetings represented by two arrays, start and end, where start[i] represents the start time of the ith meeting and end[i] represents the end time of the ith meeting, determine the maximum number of meetings that can be accommodated in the meeting room if only one meeting can be held at a time.

## Core idea

Pair each meeting's start and end. Sort by end time, then greedily accept a meeting only when its start is strictly greater than the finish time of the last accepted meeting.

## Greedy choice and correctness

The earliest-finishing available meeting leaves the largest remaining time window. The standard exchange argument shows replacing the first meeting of an optimal schedule with this meeting preserves feasibility and cannot decrease the number scheduled.

## Complexity

Time O(n log n); auxiliary space O(n) for the paired meeting list plus O(log n) sorting stack.

## Pitfalls and assumptions

The common GFG formulation uses strict start > previousEnd. This differs from interval problems where touching endpoints may be allowed. The source uses 0 as the initial end time, so this upgraded version uses the smallest integer instead, allowing negative time values too. start and end must have equal lengths.

## C++17 implementation

```cpp
#include <algorithm>
#include <limits>
#include <utility>
#include <vector>

// Uses the strict compatibility rule from the common N-meetings formulation:
// a meeting is selected only when start > the previous meeting's end.
int maxMeetings(std::vector<int>& start, std::vector<int>& end) {
    if (start.size() != end.size() || start.empty()) return 0;

    std::vector<std::pair<int, int>> meetings;
    meetings.reserve(start.size());
    for (std::size_t i = 0; i < start.size(); ++i) {
        meetings.emplace_back(end[i], start[i]);
    }

    std::sort(meetings.begin(), meetings.end());

    int count = 0;
    int lastEnd = std::numeric_limits<int>::min();

    for (const auto& [finish, begin] : meetings) {
        if (begin > lastEnd) {
            ++count;
            lastEnd = finish;
        }
    }
    return count;
}
```

## Original examples

```
Input : Start = [1, 3, 0, 5, 8, 5] , End = [2, 4, 6, 7, 9, 9]
Output : 4
Explanation : The meetings that can be accommodated in meeting room are (1,2) , (3,4) , (5,7) , (8,9).
```

```
Input : Start = [10, 12, 20] , End = [20, 25, 30]
Output : 1
Explanation : Given the start and end time, only one meeting can be held in meeting room.
```

## Edge cases to rehearse

No meetings; one meeting; meetings in reverse order; equal finish times; a meeting starting exactly when the previous one ends.

## Active recall

- Why sort by finish time? Why is the compatibility test strict in this version?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
