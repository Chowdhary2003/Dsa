# Maximum Activities

> **Pattern:** Activity selection / earliest finish time

## Problem / source context

> **Source gap:** The original note did not include a formal problem statement. The context below is inferred from the supplied function and has not been replaced with an external problem statement.

The implementation selects a maximum-size set of mutually compatible activities by sorting them by finish time and then choosing the next activity whose start time is at or after the previously selected activity's finish time. This description is inferred from the function logic; the original problem statement was not present in the C++ file.

## Core idea

Sort activities by finish time, then accept an activity when its start is at or after the previous selected finish time.

## Greedy choice and correctness

Selecting the compatible activity with the earliest finish leaves the most time for the remaining activities. An exchange argument transforms an optimal schedule to one beginning with this activity without reducing its size.

## Complexity

Time O(n log n); auxiliary space O(n) for the activity pairs plus sorting stack.

## Pitfalls and assumptions

The original problem statement was absent; the intended activity-selection problem is inferred from the function. The original code failed on empty input; this version returns 0. This note uses start >= previousFinish, unlike the strict comparison in the supplied N Meetings formulation. Align the comparison with the judge's endpoint convention.

## C++17 implementation

```cpp
#include <algorithm>
#include <utility>
#include <vector>

// The intended activity-selection problem is inferred from the original function.
int maximumActivities(const std::vector<int>& start,
                      const std::vector<int>& finish) {
    if (start.size() != finish.size() || start.empty()) return 0;

    std::vector<std::pair<int, int>> activities;
    activities.reserve(start.size());

    for (std::size_t i = 0; i < start.size(); ++i) {
        activities.emplace_back(finish[i], start[i]);
    }

    std::sort(activities.begin(), activities.end());

    int count = 0;
    int lastFinish = 0;
    bool hasSelected = false;

    for (const auto& [end, begin] : activities) {
        if (!hasSelected || begin >= lastFinish) {
            ++count;
            lastFinish = end;
            hasSelected = true;
        }
    }
    return count;
}
```

## Original examples

_No original test cases were included in the source note. Add judge samples here when available._

## Edge cases to rehearse

Empty arrays; one activity; all activities overlap; finish-time ties; an activity starting exactly at the previous finish.

## Active recall

- What does earliest finish maximize? How do the endpoint rules differ from the N Meetings note?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
