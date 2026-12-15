# Find XOR of Numbers from L to R

<sub>XOR patterns · prefix aggregation</sub>

## Problem

Compute the bitwise XOR of every integer in the inclusive range `[L, R]`.

## Key idea

The prefix XOR from zero follows a four-value cycle based on `n mod 4`: `n`, `1`, `n + 1`, `0`. The range is the XOR of two prefixes because the shared prefix cancels.

## Algorithm

Return `prefix(R) ^ prefix(L - 1)`. When `L == 0`, the left prefix is the empty prefix and equals zero.

## Complexity

`O(1)` time · `O(1)` auxiliary space

## Edge cases and assumptions

Inputs must satisfy `0 <= L <= R`. The `L == 0` case must not call the prefix function with `-1`.

## Revision cues

XOR prefix identities are useful whenever a range operation can be expressed as `prefix(R) XOR prefix(L-1)`.

**Self-test:** Evaluate the prefix cycle for `n = 0, 1, 2, 3, 4`; then calculate the range `[0, 3]`.

## Reference implementation

C++17 · [Open source file](../../solutions/xor-range.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source had no complete prompt; this note reconstructs the inclusive-range contract from the two prefix-XOR functions. The original implementation did not guard `L == 0`; the upgraded function does.
