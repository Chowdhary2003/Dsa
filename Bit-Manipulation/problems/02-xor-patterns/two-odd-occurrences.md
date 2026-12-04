# Find Two Numbers with Odd Occurrences

<sub>XOR patterns · partition by a distinguishing bit</sub>

## Problem

Find the two values that occur an odd number of times when every other value occurs an even number of times.

## Key idea

XORing the complete input cancels every even-frequency value and leaves the XOR of the two odd-frequency values. A set bit in that result separates the two values into different groups.

## Algorithm

Compute the aggregate XOR, isolate its lowest set bit, then XOR each partition separately. Return the pair in descending order to match the supplied note.

## Complexity

`O(n)` time · `O(1)` auxiliary space

## Edge cases and assumptions

Exactly two values must have odd frequency, and all other values must have even frequency. The original GFG-style input used a `long long` array.

## Revision cues

This is the same core pattern as Single Number III. The difference is the frequency guarantee and original return convention.

**Self-test:** Trace `[1, 2, 1, 3, 2, 5]`; the two odd-frequency values are `3` and `5`.

## Reference implementation

C++17 · [Open source file](../../solutions/two-odd-occurrences.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied note described the algorithm through code rather than a full prompt; the frequency guarantee and descending return order are inferred from that implementation. The implementation uses unsigned bit operations to isolate the distinguishing bit. Signed conversion assumes the usual two’s-complement judge platform.
