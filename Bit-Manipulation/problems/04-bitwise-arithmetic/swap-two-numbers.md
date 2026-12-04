# Swap Two Numbers Without a Temporary Variable

<sub>Bitwise arithmetic · XOR identity</sub>

## Problem

Swap two integer values without introducing a third storage variable.

## Key idea

XOR is reversible: if `a` and `b` are updated in sequence with XOR, the original values can be reconstructed in the opposite variable.

## Algorithm

Apply `a ^= b`, then `b ^= a`, then `a ^= b`.

## Complexity

`O(1)` time · `O(1)` auxiliary space

## Edge cases and assumptions

The XOR method is included for the exercise. In real code, prefer `std::swap`: it is clearer and compilers optimize it well. The source addition/subtraction method can overflow.

## Revision cues

The XOR identity is interesting, but “no temporary variable” is not a practical optimization goal in modern C++.

**Self-test:** Test two different values, equal values, zero, and negative values. Explain why the addition/subtraction version is unsafe for extreme integers.

## Reference implementation

C++17 · [Open source file](../../solutions/swap-two-numbers.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source had no full platform statement; the task and pair-return convention are reconstructed from its function. The implementation uses XOR rather than addition/subtraction to avoid signed-overflow risk.
