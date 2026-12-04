# Minimum Bit Flips to Convert Number

<sub>Fundamentals · XOR and popcount</sub>

## Problem

Find the minimum number of bit positions that must change to turn `start` into `goal`.

## Key idea

A bit differs exactly where `start XOR goal` has a one. The answer is therefore the population count (Hamming weight) of the XOR result.

## Algorithm

Compute `difference = start ^ goal`, then count its set bits. The implementation uses `x &= x - 1` to clear one set bit per iteration.

## Complexity

`O(number of set bits)` time, at most `O(W)` for a W-bit value · `O(1)` space

## Edge cases and assumptions

The implementation treats inputs as 32-bit unsigned bit patterns, so negative signed inputs should be converted intentionally by the caller if required.

## Revision cues

XOR is the standard way to identify differing positions. `x & (x - 1)` clears the lowest set bit.

**Self-test:** For `10 (1010₂)` and `7 (0111₂)`, XOR gives `1101₂`, which contains three set bits.

## Reference implementation

C++17 · [Open source file](../../solutions/minimum-bit-flips.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The source examples are retained conceptually; the code now uses an explicit 32-bit unsigned domain.
