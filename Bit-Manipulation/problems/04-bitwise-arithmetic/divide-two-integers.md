# Divide Two Integers

<sub>Bitwise arithmetic · binary long division</sub>

## Problem

Divide two signed 32-bit integers without using multiplication, division, or modulo. The quotient truncates toward zero and is clamped to the signed 32-bit range.

## Key idea

Repeatedly subtracting the largest shifted divisor that fits is binary long division. Working with widened unsigned magnitudes avoids overflow when taking the magnitude of the minimum signed integer.

## Algorithm

Handle division by zero and the `INT_MIN / -1` overflow case. Then test divisor multiples from bit 31 down to bit 0, subtracting each one that fits and setting the corresponding quotient bit.

## Complexity

`O(W)` time · `O(1)` auxiliary space, where `W = 32` for the specified integer width

## Edge cases and assumptions

Division by zero is rejected with `std::invalid_argument`. `INT_MIN / -1` is clamped to `INT_MAX`, as required by the source problem.

## Revision cues

Do not call `abs(INT_MIN)` in the original signed type. Widen before negating. Keep sign handling separate from magnitude arithmetic.

**Self-test:** Test `10 / 3 = 3`, `7 / -3 = -2`, `INT_MIN / -1 = INT_MAX`, and division by zero.

## Reference implementation

C++17 · [Open source file](../../solutions/divide-two-integers.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The original repeated-doubling code is replaced with a predictable 32-step binary long-division implementation.
