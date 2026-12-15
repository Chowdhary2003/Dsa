# Print Prime Factors of a Number

<sub>Number theory · trial division</sub>

## Problem

Return the distinct prime factors of a positive integer in ascending order.

## Key idea

If a candidate factor divides the number, record it once and divide out all copies. After testing through the square root, any remaining value greater than one is prime.

## Algorithm

Try factors while `factor <= n / factor`. For each factor, append it once and repeatedly divide it out. Append the remaining prime, if any.

## Complexity

`O(√n)` time · `O(log n)` output space

## Edge cases and assumptions

This preserves the source behavior of listing each prime factor once, not with multiplicity. Inputs below two return an empty list.

## Revision cues

Distinguish unique prime factors (`12 -> [2, 3]`) from prime factorization with multiplicity (`12 -> [2, 2, 3]`).

**Self-test:** Test `60 -> [2, 3, 5]`, `97 -> [97]`, and `1 -> []`. What changes if factors must be repeated?

## Reference implementation

C++17 · [Open source file](../../solutions/prime-factors.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The supplied source had no full problem statement; “distinct” prime factors (each factor once) is inferred from dividing out all copies after recording a factor. The source scanned all the way to n. The upgraded trial-division loop stops at the square root and handles the final remaining prime.
