# Gas Station / Circular Tour

> **Pattern:** Greedy reset / circular route

## Problem / source context

> **Source gap:** The original note did not include a formal problem statement. The context below is inferred from the supplied function and has not been replaced with an external problem statement.

The implementation searches for a starting gas-station index from which a complete circular route can be travelled without the running fuel balance becoming negative. It returns the starting index, or `-1` if no valid starting index is found. This description is inferred from the function logic; the original problem statement was not present in the C++ file.

## Core idea

Track total net fuel and current tank. When the current tank becomes negative at station i, none of the candidate starts since the previous reset can work, so restart at i + 1. If total net fuel is negative, no solution exists.

## Greedy choice and correctness

If starting at candidate s fails at i, the total gain from s through i is negative. Starting at any station between s and i would have an even smaller prefix surplus relative to that segment, so those starts can also be discarded. The total-sum condition is necessary and sufficient for some start to exist.

## Complexity

Time O(n); auxiliary space O(1).

## Pitfalls and assumptions

The original statement was absent; the route interpretation is inferred from the original function. Use a wide accumulator to avoid overflow. gas and cost must have equal length and n must match their length.

## C++17 implementation

```cpp
#include <vector>

// Returns a valid starting station, or -1 if the circular route is impossible.
// n must equal gas.size() and cost.size().
int minimumStartingIndex(const std::vector<int>& gas,
                         const std::vector<int>& cost,
                         int n) {
    if (n <= 0 || gas.size() != cost.size() ||
        static_cast<int>(gas.size()) != n) {
        return -1;
    }

    long long totalBalance = 0;
    long long currentTank = 0;
    int start = 0;

    for (int i = 0; i < n; ++i) {
        const long long gain = static_cast<long long>(gas[i]) - cost[i];
        totalBalance += gain;
        currentTank += gain;

        if (currentTank < 0) {
            start = i + 1;
            currentTank = 0;
        }
    }

    return totalBalance < 0 ? -1 : start % n;
}
```

## Original examples

_No original test cases were included in the source note. Add judge samples here when available._

## Edge cases to rehearse

Empty route; one station; total gas below total cost; total gas equal to cost; a valid start near the end that wraps around.

## Active recall

- Why can every candidate start between the old start and the first failed station be skipped? What does total gas - total cost tell us?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
