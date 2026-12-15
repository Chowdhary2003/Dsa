# Set the rightmost unset bit

<sub>Fundamentals · bit tricks</sub>

## Problem

Set the least-significant zero bit of a non-negative integer.

## Key idea

Adding one flips the trailing run of ones to zeros and sets the first zero above them. OR-ing the original value with `value + 1` keeps all original one-bits and sets that first zero.

## Algorithm

Return `value | (value + 1)` in a fixed-width unsigned domain.

## Complexity

`O(1)` time · `O(1)` auxiliary space

## Edge cases and assumptions

This repository defines the operation over 32-bit unsigned values. `UINT32_MAX` has no unset bit and therefore remains unchanged after unsigned wraparound.

## Revision cues

The identity depends on binary increment. State the integer width and signedness before using it in production code.

**Self-test:** Trace `5 = 0101₂` to `7 = 0111₂`; also test `0` and `UINT32_MAX`.

## Reference implementation

C++17 · [Open source file](../../solutions/set-rightmost-unset-bit.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source had no full problem statement; the task is reconstructed from the implementation and assumes a non-negative fixed-width input. The original `int` expression can overflow for `INT_MAX`; the upgraded implementation makes the 32-bit unsigned domain explicit.
