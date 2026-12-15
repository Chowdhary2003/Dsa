# Single Number

<sub>XOR patterns · pairs cancel</sub>

## Problem

Every array value appears twice except one value. Find the value that appears once.

## Key idea

XOR is associative and commutative, `x ^ x = 0`, and `x ^ 0 = x`. Every duplicate pair cancels, leaving the unique value.

## Algorithm

Initialize the answer to zero and XOR every array value into it.

## Complexity

`O(n)` time · `O(1)` auxiliary space

## Edge cases and assumptions

The input must be non-empty under the stated problem, and exactly one value must have odd frequency while all other frequencies are even (the usual statement says twice).

## Revision cues

Use this as the first XOR pattern to learn. It generalizes to two unique values and frequency-modulo problems.

**Self-test:** Trace `[4, 1, 2, 1, 2]`: reorder the XOR pairs mentally and show why only `4` remains.

## Reference implementation

C++17 · [Open source file](../../solutions/single-number.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

Matches the supplied problem statement and O(1)-space requirement.
