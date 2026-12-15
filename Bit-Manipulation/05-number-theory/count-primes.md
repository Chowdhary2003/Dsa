# Count Primes (Sieve of Eratosthenes)

<sub>Number theory · sieve</sub>

## Problem

Count the prime numbers strictly less than `n`.

## Key idea

Start by treating every number as prime. For each prime candidate `p`, mark its multiples as composite, beginning at `p * p` because smaller multiples have already been handled.

## Algorithm

Use a boolean table of size `n`, clear indices zero and one, cross out multiples, then count the remaining prime flags.

## Complexity

`O(n log log n)` time · `O(n)` space

## Edge cases and assumptions

The range is `[0, n)`, not `[0, n]`. Values below three return zero.

## Revision cues

Starting at `p * p` avoids redundant work. Use a widened multiplication for the loop condition and multiple start.

**Self-test:** For `n = 10`, the primes are `2, 3, 5, 7`, so the answer is `4`. Test `n = 0`, `1`, and `2`.

## Reference implementation

C++17 · [Open source file](../../solutions/count-primes.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The source complexity was labelled O(n) time and O(1) space; the sieve uses O(n) storage and O(n log log n) time.
