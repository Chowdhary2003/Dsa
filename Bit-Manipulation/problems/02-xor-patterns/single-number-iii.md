# Single Number III

<sub>XOR patterns · partition by a distinguishing bit</sub>

## Problem

Exactly two values appear once and every other value appears twice. Return the two unique values in linear time and constant extra space.

## Key idea

XORing the whole array cancels all pairs and leaves `a ^ b`. Since `a` and `b` differ, at least one bit is set in that XOR. Partitioning by that bit places `a` and `b` in different groups.

## Algorithm

1. XOR all values. 2. Isolate its lowest set bit with `x & (~x + 1)` in an unsigned type. 3. XOR values in the two groups independently.

## Complexity

`O(n)` time · `O(1)` auxiliary space (excluding the two-element return value)

## Edge cases and assumptions

The input guarantee must be true; otherwise the partition has no well-defined pair of unique values.

## Revision cues

The isolated bit is a partition key, not the answer. Each group XORs away all duplicate pairs.

**Self-test:** Use `[1, 2, 1, 3, 2, 5]`. The combined XOR is `3 ^ 5`; identify a bit on which they differ.

## Reference implementation

C++17 · [Open source file](../../solutions/single-number-iii.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The returned pair is sorted for deterministic tests; the problem permits either order.
