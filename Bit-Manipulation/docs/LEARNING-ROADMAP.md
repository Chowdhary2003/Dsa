# Learning Roadmap

Follow the groups in order. Each group introduces a small set of reusable operations before moving to problems that combine them.

## 1. Bit basics

Study in this order: [Odd/even](../problems/01-bit-basics/check-odd-even.md) → [K-th bit](../problems/01-bit-basics/kth-bit.md) → [Power of two](../problems/01-bit-basics/power-of-two.md) → [Set rightmost unset bit](../problems/01-bit-basics/set-rightmost-unset-bit.md) → [Minimum bit flips](../problems/01-bit-basics/minimum-bit-flips.md).

**Exit check:** explain masks, shifts, lowest set bit, and why unsigned types are useful for bit operations.

## 2. XOR patterns

Study [Single Number](../problems/02-xor-patterns/single-number.md) first. Then compare [Single Number II](../problems/02-xor-patterns/single-number-ii.md), [Single Number III](../problems/02-xor-patterns/single-number-iii.md), [Two odd occurrences](../problems/02-xor-patterns/two-odd-occurrences.md), and [XOR range](../problems/02-xor-patterns/xor-range.md).

**Exit check:** state which frequency conditions make XOR cancellation valid, and derive the distinguishing-bit partition.

## 3. Bitmasks and subsets

Read [Power set](../problems/03-bitmasks-and-subsets/subsets-power-set.md) before [Maximum AND](../problems/03-bitmasks-and-subsets/maximum-and-value.md).

**Exit check:** explain why n elements have `2^n` subsets and why a greedy high-to-low bit test for maximum AND needs at least two supporting indices.

## 4. Bitwise arithmetic

Study [Binary exponentiation](../problems/04-bitwise-arithmetic/pow-x-n.md), then [Division](../problems/04-bitwise-arithmetic/divide-two-integers.md), then [XOR swap](../problems/04-bitwise-arithmetic/swap-two-numbers.md).

**Exit check:** implement exponentiation by squaring from memory and explain signed overflow boundaries.

## 5. Number theory companions

Finish with [All divisors](../problems/05-number-theory/all-divisors.md), [Prime counting](../problems/05-number-theory/count-primes.md), [Total set bits](../problems/05-number-theory/count-total-set-bits.md), and [Distinct prime factors](../problems/05-number-theory/print-prime-factors.md).

**Exit check:** recognize square-root factor-pair enumeration, sieve marking, and periodic bit-count cycles.

## Suggested session loop

1. **Learn (10–15 min):** read the problem and key idea; close the implementation and explain the algorithm aloud.
2. **Rebuild (10–20 min):** write the solution from memory in a blank file.
3. **Test (5 min):** run the sample and edge cases; compile with warnings enabled if possible.
4. **Record (2 min):** write one sentence about the mistake or insight most likely to be forgotten.
5. **Revisit:** use the 1-day, 3-day, 7-day, and 14-day cadence in the [revision guide](REVISION-GUIDE.md).
