# DSA · Bit Manipulation

A focused, revision-friendly C++17 repository for bit manipulation and the closely related number-theory problems present in the original collection.

**19 problems · 5 learning groups · 19 reusable reference implementations · automated tests**

## Start here

1. Read the [learning roadmap](docs/LEARNING-ROADMAP.md) in order.
2. Open a problem note, understand the key idea, then study its linked implementation.
3. Predict the self-test answers before running the tests.
4. Use the [bitwise cheat sheet](docs/BITWISE-CHEATSHEET.md) for quick pattern recall.
5. Revisit problems with the [revision guide](docs/REVISION-GUIDE.md).

## Problem index

| Learning group | Problems |
|---|---|
| [01 · Bit basics](problems/01-bit-basics/) | [Odd or even](problems/01-bit-basics/check-odd-even.md) · [K-th bit](problems/01-bit-basics/kth-bit.md) · [Power of two](problems/01-bit-basics/power-of-two.md) · [Set rightmost unset bit](problems/01-bit-basics/set-rightmost-unset-bit.md) · [Minimum bit flips](problems/01-bit-basics/minimum-bit-flips.md) |
| [02 · XOR patterns](problems/02-xor-patterns/) | [Single Number](problems/02-xor-patterns/single-number.md) · [Single Number II](problems/02-xor-patterns/single-number-ii.md) · [Single Number III](problems/02-xor-patterns/single-number-iii.md) · [Two odd occurrences](problems/02-xor-patterns/two-odd-occurrences.md) · [XOR range](problems/02-xor-patterns/xor-range.md) |
| [03 · Bitmasks and subsets](problems/03-bitmasks-and-subsets/) | [Power set](problems/03-bitmasks-and-subsets/subsets-power-set.md) · [Maximum AND](problems/03-bitmasks-and-subsets/maximum-and-value.md) |
| [04 · Bitwise arithmetic](problems/04-bitwise-arithmetic/) | [Divide two integers](problems/04-bitwise-arithmetic/divide-two-integers.md) · [Swap without temporary](problems/04-bitwise-arithmetic/swap-two-numbers.md) · [Pow(x, n)](problems/04-bitwise-arithmetic/pow-x-n.md) |
| [05 · Number theory](problems/05-number-theory/) | [All divisors](problems/05-number-theory/all-divisors.md) · [Count primes](problems/05-number-theory/count-primes.md) · [Count total set bits](problems/05-number-theory/count-total-set-bits.md) · [Distinct prime factors](problems/05-number-theory/print-prime-factors.md) |

## Repository layout

```text
.
├── problems/       # Explanations, assumptions, complexity, revision cues
├── solutions/      # One reusable C++17 header per problem
├── tests/          # Deterministic smoke tests for every reference solution
├── docs/           # Roadmap, bitwise cheat sheet, revision workflow
├── templates/      # Consistent template for future problem notes
├── scripts/        # Repository consistency checks
└── CMakeLists.txt  # Build and run the C++ smoke tests
```

## Build and test

Requirements: a C++17 compiler and CMake 3.16 or newer.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

No external libraries or network access are required.

## Quality conventions

- Every solution is a self-contained C++17 header, uses `std::` qualification, and lives in a problem-specific namespace.
- Explanations and implementations are separated so code can be reused without copying Markdown.
- Integer width, signedness, indexing convention, and important input guarantees are stated where they affect correctness.
- Complexity describes the actual algorithm and includes auxiliary-space assumptions.
- The test target includes example checks and bounded comparisons against straightforward reference implementations; it is not a replacement for exhaustive or platform-specific tests.

## Important corrections made during the upgrade

- Corrected `Pow(x, n)` to **O(log |n|)** time.
- Corrected the Sieve of Eratosthenes to **O(n log log n)** time and **O(n)** space.
- Added the `L = 0` case to inclusive range XOR.
- Replaced signed `1 << 31` mask construction with an unsigned 32-bit mask.
- Corrected the maximum-AND sample explanation: `8 & 12` equals `8`, not `0`.
- Removed overflow-prone addition/subtraction swapping in favor of an XOR exercise implementation, while recommending `std::swap` in production.
- Avoided overflow-prone square checks and signed loop growth in divisor/counting routines.
- Made zero-based and one-based K-th-bit indexing explicit.

## Scope

This repository keeps the original 19-problem scope. Number-theory and binary-exponentiation entries remain because they were part of the supplied collection; they are grouped separately instead of being presented as pure bit-manipulation problems.
