# Power of Two

<sub>Fundamentals · bit tricks</sub>

## Problem

Return true when a positive integer is an exact power of two.

## Key idea

A positive power of two has exactly one set bit. Subtracting one turns that bit off and turns all lower bits on; ANDing the two values therefore gives zero.

## Algorithm

Require `n > 0`, then check `(n & (n - 1)) == 0`.

## Complexity

`O(1)` time · `O(1)` auxiliary space

## Edge cases and assumptions

Zero and all negative values must return false. The positivity check is essential.

## Revision cues

Memorize the family: `n & (n - 1)` removes the lowest set bit. It is useful for bit counting and power-of-two tests.

**Self-test:** Test `1`, `16`, `3`, `0`, and `-8`. Explain why the positivity guard is needed.

## Reference implementation

C++17 · [Open source file](../../solutions/power-of-two.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The reference implementation uses the original integer domain and guard.
