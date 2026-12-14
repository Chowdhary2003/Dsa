# Bit Manipulation — Problem Dashboard

**19 problems · 5 topic groups · 19 C++17 reference solutions**

A single index for browsing the repository in GitHub. Open a problem for its explanation, edge cases, revision cues, and self-test; open its paired `.hpp` file for the implementation.

## Topic overview

| Topic | Problems | Main patterns | Folder |
|---|---:|---|---|
| **01 · Bit basics** | **5** | parity, shifts, masks, bit tricks, popcount | [Browse](problems/01-bit-basics/) |
| **02 · XOR patterns** | **5** | cancellation, prefix XOR, bit partitioning, modulo-three states | [Browse](problems/02-xor-patterns/) |
| **03 · Bitmasks and subsets** | **2** | greedy mask construction, power sets, backtracking | [Browse](problems/03-bitmasks-and-subsets/) |
| **04 · Bitwise arithmetic** | **3** | XOR identity, binary long division, binary exponentiation | [Browse](problems/04-bitwise-arithmetic/) |
| **05 · Number theory** | **4** | factor pairs, sieve, set-bit cycles, trial division | [Browse](problems/05-number-theory/) |

## Problem index

Expand only the topic you need. The tables keep the problem link, central technique, complexity, and implementation together.

<details>
<summary><strong>01 · Bit basics</strong> — 5 problems</summary>

| Problem | Core pattern | Time | Space | C++17 |
|---|---|---:|---:|---|
| [Check if a number is odd or even](problems/01-bit-basics/check-odd-even.md) | Parity (`n % 2`) | `O(1)` | `O(1)` | [Code](solutions/check-odd-even.hpp) |
| [Check whether the K-th bit is set](problems/01-bit-basics/kth-bit.md) | Shift + mask | `O(1)` | `O(1)` | [Code](solutions/kth-bit.hpp) |
| [Minimum Bit Flips to Convert Number](problems/01-bit-basics/minimum-bit-flips.md) | XOR + popcount | `O(W)` worst case | `O(1)` | [Code](solutions/minimum-bit-flips.hpp) |
| [Power of Two](problems/01-bit-basics/power-of-two.md) | `n & (n - 1)` | `O(1)` | `O(1)` | [Code](solutions/power-of-two.hpp) |
| [Set the rightmost unset bit](problems/01-bit-basics/set-rightmost-unset-bit.md) | Bitwise OR with `(n + 1)` | `O(1)` | `O(1)` | [Code](solutions/set-rightmost-unset-bit.hpp) |

</details>

<details>
<summary><strong>02 · XOR patterns</strong> — 5 problems</summary>

| Problem | Core pattern | Time | Space | C++17 |
|---|---|---:|---:|---|
| [Single Number](problems/02-xor-patterns/single-number.md) | Duplicate-pair cancellation | `O(n)` | `O(1)` | [Code](solutions/single-number.hpp) |
| [Single Number II](problems/02-xor-patterns/single-number-ii.md) | Per-bit state modulo 3 | `O(n)` | `O(1)` | [Code](solutions/single-number-ii.hpp) |
| [Single Number III](problems/02-xor-patterns/single-number-iii.md) | XOR + distinguishing-bit split | `O(n)` | `O(1)` | [Code](solutions/single-number-iii.hpp) |
| [Find Two Numbers with Odd Occurrences](problems/02-xor-patterns/two-odd-occurrences.md) | XOR + two-way partition | `O(n)` | `O(1)` | [Code](solutions/two-odd-occurrences.hpp) |
| [Find XOR of Numbers from L to R](problems/02-xor-patterns/xor-range.md) | Four-case prefix-XOR cycle | `O(1)` | `O(1)` | [Code](solutions/xor-range.hpp) |

</details>

<details>
<summary><strong>03 · Bitmasks and subsets</strong> — 2 problems</summary>

| Problem | Core pattern | Time | Space | C++17 |
|---|---|---:|---:|---|
| [Maximum AND Value](problems/03-bitmasks-and-subsets/maximum-and-value.md) | Greedy high-to-low bit building | `O(32n)` | `O(1)` | [Code](solutions/maximum-and-value.hpp) |
| [Subsets (Power Set)](problems/03-bitmasks-and-subsets/subsets-power-set.md) | Include/exclude backtracking | `O(n · 2ⁿ)` | `O(n)` auxiliary | [Code](solutions/subsets.hpp) |

</details>

<details>
<summary><strong>04 · Bitwise arithmetic</strong> — 3 problems</summary>

| Problem | Core pattern | Time | Space | C++17 |
|---|---|---:|---:|---|
| [Swap Two Numbers Without a Temporary Variable](problems/04-bitwise-arithmetic/swap-two-numbers.md) | XOR swap identity | `O(1)` | `O(1)` | [Code](solutions/swap-two-numbers.hpp) |
| [Divide Two Integers](problems/04-bitwise-arithmetic/divide-two-integers.md) | Binary long division | `O(W)` | `O(1)` | [Code](solutions/divide-two-integers.hpp) |
| [Pow(x, n)](problems/04-bitwise-arithmetic/pow-x-n.md) | Binary exponentiation | `O(log \|n\|)` | `O(1)` | [Code](solutions/pow-x-n.hpp) |

</details>

<details>
<summary><strong>05 · Number theory</strong> — 4 problems</summary>

| Problem | Core pattern | Time | Space | C++17 |
|---|---|---:|---:|---|
| [All Divisors of a Number](problems/05-number-theory/all-divisors.md) | Square-root factor pairs | `O(√n)` | `O(√n)` output | [Code](solutions/all-divisors.hpp) |
| [Count Primes (Sieve of Eratosthenes)](problems/05-number-theory/count-primes.md) | Sieve of Eratosthenes | `O(n log log n)` | `O(n)` | [Code](solutions/count-primes.hpp) |
| [Count Total Set Bits](problems/05-number-theory/count-total-set-bits.md) | Repeating bit cycles | `O(log n)` | `O(1)` | [Code](solutions/count-total-set-bits.hpp) |
| [Print Prime Factors of a Number](problems/05-number-theory/print-prime-factors.md) | Trial division to √n | `O(√n)` | `O(log n)` output | [Code](solutions/prime-factors.hpp) |

</details>

---

## Keep the index current

When adding a problem, use the existing topic folder (or create a numbered topic folder), add its Markdown note and solution header, then add **one row** to that topic’s table above. For a new topic, add one row to the topic overview and one expandable section below.

**GitHub-only workflow:** edit this `README.md` directly with GitHub’s web editor and commit the change. This index is intentionally static—GitHub Markdown does not automatically discover and summarize files across folders, so there is no hidden setup or automation to maintain.
