# Single Number II

<sub>XOR patterns · bit states modulo three</sub>

## Problem

Every value appears three times except one value that appears once. Find the unique value in linear time and constant extra space.

## Key idea

Track each bit position modulo three. `ones` stores bit positions seen once so far; `twos` stores positions seen twice. A third occurrence clears that bit from both states.

## Algorithm

For each number, update `ones = (ones ^ x) & ~twos`, then update `twos = (twos ^ x) & ~ones`.

## Complexity

`O(n)` time · `O(1)` auxiliary space for a fixed-width integer

## Edge cases and assumptions

The occurrence-frequency guarantee is essential. The routine assumes the repeated frequency is exactly three.

## Revision cues

The state update order matters: update `ones` first, then compute `twos` using the new `ones` value.

**Self-test:** Trace the sequence `[2, 2, 3, 2]` and explain what each state represents after every input.

## Reference implementation

C++17 · [Open source file](../../solutions/single-number-ii.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The original state-machine approach is preserved; namespace and includes are standardized.
