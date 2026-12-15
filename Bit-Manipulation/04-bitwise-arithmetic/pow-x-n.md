# Pow(x, n)

<sub>Bitwise arithmetic · binary exponentiation</sub>

## Problem

Compute `x` raised to an integer exponent `n`, including negative exponents.

## Key idea

Write the exponent in binary. When its lowest bit is one, multiply the answer by the current base; square the base and shift the exponent right at every step.

## Algorithm

For negative exponents, invert the base and negate a widened exponent. Then use exponentiation by squaring until the exponent becomes zero.

## Complexity

`O(log |n|)` time · `O(1)` auxiliary space

## Edge cases and assumptions

Widen the exponent before negation so `INT_MIN` is safe. Floating-point overflow, underflow, and `0` raised to a negative power follow normal floating-point behavior.

## Revision cues

Binary exponentiation reduces the number of multiplications from linear in the exponent to logarithmic.

**Self-test:** Trace `2^10`: the exponent bits are `1010₂`. Also test `2^-2` and the `INT_MIN` exponent with base `1`.

## Reference implementation

C++17 · [Open source file](../../solutions/pow-x-n.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The source listed O(n) time, but the supplied loop halves the exponent each iteration; the correct complexity is O(log |n|).
