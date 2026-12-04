# Next Greater Number (Next Permutation)

> **Pattern:** Permutation / lexicographic successor — not greedy

## Problem / source context

> **Source gap:** The original note did not include a formal problem statement. The context below is inferred from the supplied function and has not been replaced with an external problem statement.

The implementation finds the next greater number that can be formed by rearranging the digits of the input string. It returns `"-1"` when no greater arrangement exists. This description is inferred from the function logic; the original problem statement was not present in the C++ file.

## Core idea

Find the rightmost ascent. Swap its left value with the smallest larger value in the suffix (the rightmost larger value), then reverse the suffix to obtain the smallest possible greater permutation.

## Greedy choice and correctness

The pivot is the rightmost position that can be increased. The suffix is non-increasing, so choosing the rightmost value greater than the pivot gives the smallest increase; reversing the suffix makes the remaining digits ascending and therefore minimizes the result.

## Complexity

Time O(n); the input string is passed by value, so O(n) storage is used for the returned/mutable string. Extra working space is O(1).

## Pitfalls and assumptions

This is the next-permutation pattern, not a greedy selection problem. The original note omitted the problem statement and its context is inferred. Handle strings shorter than two characters before computing size - 2.

## C++17 implementation

```cpp
#include <algorithm>
#include <string>

// Returns the next lexicographically greater permutation of the digits,
// or "-1" when no greater permutation exists.
std::string nextGreater(std::string s) {
    if (s.size() < 2) return "-1";

    int pivot = static_cast<int>(s.size()) - 2;
    while (pivot >= 0 && s[pivot] >= s[pivot + 1]) {
        --pivot;
    }

    if (pivot < 0) return "-1";

    int successor = static_cast<int>(s.size()) - 1;
    while (s[successor] <= s[pivot]) {
        --successor;
    }

    std::swap(s[pivot], s[successor]);
    std::reverse(s.begin() + pivot + 1, s.end());
    return s;
}
```

## Original examples

_No original test cases were included in the source note. Add judge samples here when available._

## Edge cases to rehearse

Single digit; already descending digits (no answer); repeated digits; e.g. 218765 -> 251678.

## Active recall

- Why is the pivot the rightmost ascent? Why do we reverse rather than sort the suffix?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
