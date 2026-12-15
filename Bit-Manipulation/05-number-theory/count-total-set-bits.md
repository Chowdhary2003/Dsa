# Count Total Set Bits

<sub>Number theory · bit-counting pattern</sub>

## Problem

Count the total number of set bits across the binary representations of every integer from `0` through `n`.

## Key idea

At each bit position, zeros and ones form repeating cycles. For a bit value `b`, each complete cycle of length `2b` contributes exactly `b` set bits; the remaining partial cycle may contribute more.

## Algorithm

For each power-of-two bit position, add the contribution from complete cycles and from the remainder of the `[0, n]` range.

## Complexity

`O(log n)` time · `O(1)` auxiliary space

## Edge cases and assumptions

The implementation accepts a non-negative `int` and returns `long long`, since the total count can exceed the 32-bit signed range.

## Revision cues

Do not loop by repeatedly doubling a signed `int`; use a wider type. Remember the count is over all values, not just the bits in `n`.

**Self-test:** For `n = 3`, the values are `0, 1, 2, 3`; their set-bit counts are `0, 1, 1, 2`, for a total of `4`.

## Reference implementation

C++17 · [Open source file](../../solutions/count-total-set-bits.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source had no full problem statement; the range `[0, n]` is inferred from the implemented counting formula. The original loop used an `int` power-of-two variable; the upgraded implementation widens the arithmetic and return value.
