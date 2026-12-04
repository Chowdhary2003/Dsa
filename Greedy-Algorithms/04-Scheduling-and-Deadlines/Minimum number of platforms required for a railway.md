# Minimum Railway Platforms

> **Pattern:** Sweep line / two sorted event arrays

## Problem / source context

Given the arrival and departure times of all trains reaching a particular railway station, determine the minimum number of platforms required so that no train is kept waiting. Consider all trains arrive and depart on the same day.

In any particular instance, the same platform cannot be used for both the departure of one train and the arrival of another train, necessitating the use of different platforms in such cases.

## Core idea

Sort arrival and departure times separately. The next arrival needs a new platform if it occurs before or at the earliest departure; otherwise a platform becomes free. Track the maximum simultaneous count.

## Greedy choice and correctness

At each event, the number of occupied platforms changes by +1 for an arrival or -1 for a departure. The maximum prefix occupancy is the minimum number of platforms needed. Processing arrivals first on equal times enforces the source's rule that a departing train and arriving train cannot share the platform at that exact time.

## Complexity

Time O(n log n); auxiliary space O(n) for sorted copies.

## Pitfalls and assumptions

The source explicitly treats equal arrival/departure times as requiring separate platforms, so arrival <= departure processes the arrival first. Arrival and departure arrays must have equal lengths. Times are represented as HHMM-style integers, not elapsed minutes.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

int minPlatformsRequired(const std::vector<int>& arrival,
                         const std::vector<int>& departure) {
    if (arrival.size() != departure.size()) return -1;
    if (arrival.empty()) return 0;

    std::vector<int> arr = arrival;
    std::vector<int> dep = departure;
    std::sort(arr.begin(), arr.end());
    std::sort(dep.begin(), dep.end());

    int platformsInUse = 0;
    int answer = 0;
    std::size_t i = 0;
    std::size_t j = 0;

    while (i < arr.size()) {
        // Arrival first on a tie: the source requires separate platforms
        // when one train departs at the exact time another arrives.
        if (j == dep.size() || arr[i] <= dep[j]) {
            ++platformsInUse;
            answer = std::max(answer, platformsInUse);
            ++i;
        } else {
            --platformsInUse;
            ++j;
        }
    }
    return answer;
}
```

## Original examples

```
Input : Arrival = [0900, 0940, 0950, 1100, 1500, 1800] , Departure = [0910, 1200, 1120, 1130, 1900, 2000]
Output : 3
Explanation : The first , second , fifth number train can use the platform 1.
The third and sixth train can use the platform 2.
The fourth train will use platform 3.
So total we need 3 different platforms for the railway station so that no train is kept waiting.
```

```
Input : Arrival = [0900, 1100, 1235] , Departure = [1000, 1200, 1240]
Output : 1
Explanation : All the three trains can use the platform 1.
So we required only 1 platform.
```

## Edge cases to rehearse

No trains; one train; all overlap; same-time arrival and departure; departures in unsorted order.

## Active recall

- Why process arrival before departure when times are equal? What does the running count represent?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
