# Maximum AND Value

<sub>Bitmasks · greedy bit construction</sub>

## Problem

Find the maximum bitwise AND among all pairs of values at distinct indices.

## Key idea

Build the answer from the most-significant bit down. A candidate mask is feasible if at least two array elements contain every bit already selected in the answer.

## Algorithm

For each bit from 31 down to 0, tentatively set it in the mask and count values satisfying `(value & candidate) == candidate`. Keep the bit if at least two values qualify.

## Complexity

`O(32n)` time · `O(1)` auxiliary space for 32-bit values

## Edge cases and assumptions

At least two qualifying values are required because the pair must use distinct indices. Duplicate values at different indices are allowed.

## Revision cues

Greedy construction works because higher bits dominate all combinations of lower bits. Use an unsigned mask to avoid undefined behavior from `1 << 31`.

**Self-test:** For `[4, 8, 12, 16]`, the answer is `8` because `8 & 12 == 8`. For `[4, 8, 16, 2]`, it is `0`.

## Reference implementation

C++17 · [Open source file](../../solutions/maximum-and-value.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The original note’s first example incorrectly said `(8, 12)` AND equals zero; the correct value is eight. The code now uses O(1) auxiliary space.
