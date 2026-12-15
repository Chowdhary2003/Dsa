# Check if a number is odd or even

<sub>Fundamentals · parity</sub>

## Problem

Classify an integer as even when it is divisible by two, otherwise odd.

## Key idea

The remainder on division by two is zero exactly for even integers. This also works for negative values in C++.

## Algorithm

Compute `value % 2 == 0` and return the corresponding label.

## Complexity

`O(1)` time · `O(1)` auxiliary space

## Edge cases and assumptions

Zero is even; negative values are valid; do not assume inputs are positive.

## Revision cues

Parity is the lowest-bit concept. For non-negative unsigned values, `value & 1` is also a valid parity test. The modulo form is clear for signed values.

**Self-test:** Check `0`, `-3`, and `14`. Predict the result before running the test.

## Reference implementation

C++17 · [Open source file](../../solutions/check-odd-even.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source had no full problem statement; this task description is reconstructed from its function and return values. Confirm the target platform signature before submission. Source-derived signature preserved conceptually: `oddEven(N)` returns `"even"` or `"odd"`.
