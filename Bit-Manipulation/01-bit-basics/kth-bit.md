# Check whether the K-th bit is set

<sub>Fundamentals · shifts and masks</sub>

## Problem

Determine whether a selected bit in an integer is one or zero.

## Key idea

Shift the requested bit into the least-significant position, then mask with `1`. Bit numbering is not universal, so the repository exposes both conventions.

## Algorithm

- Zero-based: `k = 0` refers to the least-significant bit.
- One-based: `k = 1` refers to the least-significant bit.

## Complexity

`O(1)` time · `O(1)` auxiliary space

## Edge cases and assumptions

Validate the bit index before shifting. A shift count equal to or greater than the type width is invalid. Use an unsigned fixed-width type for predictable bit operations.

## Revision cues

`(value >> k) & 1` tests a bit. An equivalent mask form is `(value & (1u << k)) != 0`.

**Self-test:** For `value = 10` (`1010₂`), test zero-based positions `0`, `1`, and `3`. Then express the same positions using one-based indexing.

## Reference implementation

C++17 · [Open source file](../../solutions/kth-bit.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied note had no complete platform statement; the task and indexing assumptions are reconstructed from its two implementations. Confirm whether the judge expects zero-based or one-based indexing. The supplied note contained two identical zero-based versions and one one-based version. They are now given distinct names to prevent off-by-one confusion.
