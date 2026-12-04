# All Divisors of a Number

<sub>Number theory · factor pairs</sub>

## Problem

Return all positive divisors of a positive integer in ascending order.

## Key idea

Divisors occur in pairs: if `d` divides `n`, then `n / d` is also a divisor. It is enough to test candidates through the square root.

## Algorithm

Collect smaller factors in ascending order and their paired larger factors separately. Append the larger list in reverse to obtain sorted output without a sort operation.

## Complexity

`O(√n)` time · `O(√n)` output/storage space

## Edge cases and assumptions

The implementation returns an empty list for non-positive inputs. A perfect-square root must be added only once.

## Revision cues

Use `d <= n / d` instead of `d * d <= n` to avoid multiplication overflow. Pairing avoids scanning to `n`.

**Self-test:** For `n = 36`, expect `[1, 2, 3, 4, 6, 9, 12, 18, 36]`. Explain why `6` appears only once.

## Reference implementation

C++17 · [Open source file](../../solutions/all-divisors.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source included both a return-value version and a printing version, but no complete prompt; this note documents the reusable return-value behavior. The original note had both a vector-returning and a printing version. The repository keeps the reusable return-value form and removes the O(√n log n) sort.
