# Revision Guide

The goal is retrieval practice: try to reproduce the idea and code before opening the solution.

## Spaced revision cadence

Revisit each problem on the day you learn it, then after **1 day → 3 days → 7 days → 14 days → 30 days**. Move a problem to the next interval only when you can solve it without looking at the code and explain its edge cases.

## Problem recall tracker

Copy this table into your own notes and update the date/status columns as you revise.

| Problem | Recall task | Last revised | Confidence (1–5) | Next review |
|---|---|---|---:|---|
| Odd/even | Explain parity for signed values | — | — | — |
| K-th bit | Implement both index conventions safely | — | — | — |
| Power of two | Derive `n & (n - 1)` | — | — | — |
| Set rightmost unset bit | Explain the `n | (n + 1)` identity | — | — | — |
| Minimum bit flips | Reduce to popcount of XOR | — | — | — |
| Single Number | Prove duplicate cancellation | — | — | — |
| Single Number II | Rebuild the `ones` / `twos` state update | — | — | — |
| Single Number III | Derive the distinguishing-bit partition | — | — | — |
| Two odd occurrences | Explain why two groups recover both values | — | — | — |
| XOR range | Derive the modulo-four prefix cycle | — | — | — |
| Power set | Explain the `2^n` output size | — | — | — |
| Maximum AND | Rebuild the greedy candidate-mask test | — | — | — |
| Divide two integers | Handle sign and `INT_MIN` safely | — | — | — |
| Swap two numbers | Explain XOR swap and why `std::swap` is preferred | — | — | — |
| Pow(x, n) | Rebuild exponentiation by squaring | — | — | — |
| All divisors | Enumerate factor pairs through √n | — | — | — |
| Count primes | Explain why marking begins at `p * p` | — | — | — |
| Count total set bits | Derive full-cycle and remainder contributions | — | — | — |
| Prime factors | Distinguish unique factors from multiplicity | — | — | — |

## Confidence rubric

| Score | Meaning |
|---:|---|
| 1 | Cannot explain the approach yet |
| 2 | Understands the idea with notes open |
| 3 | Can code it with a few prompts |
| 4 | Can code it from memory and pass edge cases |
| 5 | Can prove it, explain trade-offs, and adapt it to a variation |

## Revision session checklist

- [ ] State the input guarantee before coding.
- [ ] Explain the invariant or identity in plain language.
- [ ] Write the implementation from memory.
- [ ] Test the smallest input, a typical input, and a boundary case.
- [ ] State time and auxiliary-space complexity.
- [ ] Note one likely bug or common pitfall.
