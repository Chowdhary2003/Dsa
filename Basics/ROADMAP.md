# Learning roadmap

Follow the order below to build reusable patterns. The folders are a navigation scheme; the sequence here is the suggested study order.

## Stage 1 — Fundamentals

Start with deterministic operations and simple contracts:

1. [Even or odd](01-fundamentals/check-whether-a-given-number-is-even-or-odd.md)
2. [Leap year](01-fundamentals/check-if-a-given-year-is-leap-year.md)
3. [Largest of three](01-fundamentals/find-the-largest-number-among-three-numbers.md)
4. [Average without integer overflow](01-fundamentals/compute-average-of-two-numbers-without-overflow.md)
5. [Swap without a third variable](01-fundamentals/swap-two-numbers-without-using-third-variable.md)
6. [Multiplication table](01-fundamentals/print-multiplication-table-of-a-number.md)

**Move on when:** You can write each function without looking, explain the input contract, and identify a boundary test.

## Stage 2 — Mathematics and number theory

Study digit operations first, then divisibility and number properties, then reusable number theory:

- **Digit patterns:** [Count digits](02-mathematics/count-digits-in-num.md) → [Sum digits](02-mathematics/sum-of-digits-of-a-number.md) → [Reverse digits](02-mathematics/reverse-digits-of-a-number-integer.md) → [Palindrome](02-mathematics/check-if-a-number-is-palindrome.md) → [Armstrong](02-mathematics/armstrongs-number-or-not.md) → [Digits that divide n](02-mathematics/count-digits-that-divide-n-evenly.md).
- **Number properties:** [Perfect square](02-mathematics/check-if-given-number-is-perfect-square.md) → [Prime check](02-mathematics/check-for-prime-number.md) → [Primes up to N / sieve](02-mathematics/print-all-prime-numbers-less-than-or-equal-to-n.md) → [Large-number divisibility by 6](02-mathematics/check-if-a-large-number-is-divisible-by-6-or-not.md).
- **Sequences and formulas:** [Factorial](02-mathematics/factorial-of-a-number.md) → [Factorial numbers up to n](02-mathematics/find-all-factorial-numbers-less-than-or-equal-to-n.md) → [Fibonacci](02-mathematics/fibonacci-number.md) → [Difference of sums](02-mathematics/difference-between-sum-of-the-squares-of-first-n-natural-numbers-and-square-of-sum.md).
- **Reusable number theory:** [GCD](02-mathematics/gcd-of-two-numbers.md) → [LCM](02-mathematics/lcm-of-two-numbers.md) → [LCM and GCD together](02-mathematics/lcm-and-gcd.md).
- **Representation:** [Digits to words](02-mathematics/print-given-digit-in-words.md).

**Move on when:** You can explain why each loop terminates, where overflow can happen, and when to use modulo, division, or a mathematical formula.

## Stage 3 — Recursion

1. [Print 1 to N](03-recursion/print-1-to-n-without-loop.md)
2. [Print N to 1](03-recursion/print-n-to-1-without-loop.md)
3. [Print a name N times](03-recursion/print-a-name-n-times.md)

**Move on when:** For every recursive function, you can name the base case, recursive step, call-stack cost, and why output order changes when the print moves before/after the recursive call.

## Stage 4 — Arrays and matrices

1. [Average of an array](04-arrays-and-matrices/average-of-an-array.md)
2. [Count odd and even values](04-arrays-and-matrices/count-odd-and-even.md)
3. [Segregate zeros and ones](04-arrays-and-matrices/segregate-0s-and-1s-in-an-array.md)
4. [Maximum in a matrix](04-arrays-and-matrices/find-the-maximum-element-in-a-matrix.md)

**Move on when:** You can describe the loop invariant and state whether the solution uses constant auxiliary space or output storage.

## Stage 5 — Strings

1. [Find a whole word in a sentence](05-strings/check-if-a-word-is-present-in-a-sentence.md)
2. [Count vowels](05-strings/count-vowels-in-a-string.md)
3. [Find all longest names](05-strings/display-the-longest-name.md)

**Move on when:** You can distinguish character scanning, tokenization, and substring search, and state the exact matching rules.

## Practice rule

For each problem, use this sequence: **recall the pattern → write pseudocode → code from memory → test normal and boundary inputs → explain complexity → schedule the next review**. Do not measure progress by how many solutions you have read; measure it by how many you can reproduce and explain without help.
