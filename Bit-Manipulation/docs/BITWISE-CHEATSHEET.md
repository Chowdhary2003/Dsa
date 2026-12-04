# Bitwise Cheat Sheet

A compact recall sheet. Read it after attempting to derive each identity yourself.

## Core operators

| Operator | Meaning | Example |
|---|---|---|
| `&` | AND: one only when both bits are one | `a & b` |
| `|` | OR: one when either bit is one | `a | b` |
| `^` | XOR: one when bits differ | `a ^ b` |
| `~` | Complement all bits in the type | `~a` |
| `<< k` | Shift left by k bit positions | `a << k` |
| `>> k` | Shift right by k positions | `a >> k` |

## Identities to know

| Identity | Use |
|---|---|
| `x ^ x = 0` | Cancel equal pairs |
| `x ^ 0 = x` | XOR identity element |
| `x & (x - 1)` | Clear the lowest set bit |
| `x & -x` | Isolate the lowest set bit; use a suitable unsigned formulation in portable code |
| `x > 0 && (x & (x - 1)) == 0` | Test a positive power of two |
| `x | (x + 1)` | Set the rightmost zero bit in a fixed-width unsigned domain |
| `a ^ b` | Mark positions where two values differ |

## XOR prefix from 0 through n

| `n mod 4` | `0 ^ 1 ^ ... ^ n` |
|---:|---|
| 0 | `n` |
| 1 | `1` |
| 2 | `n + 1` |
| 3 | `0` |

For an inclusive range `[L, R]`, use `prefix(R) ^ prefix(L - 1)`. Define the empty prefix as zero when `L == 0`.

## Population count: clear one bit at a time

```cpp
int count = 0;
while (x != 0) {
    x &= (x - 1);
    ++count;
}
```

The loop runs once per set bit.

## Lowest set bit: isolate it

For an unsigned value `x`, the lowest set bit can be isolated with:

```cpp
const unsigned lowest = x & (~x + 1u);
```

This is used to split two values that remain after XOR cancellation.

## Binary exponentiation

```cpp
while (exponent > 0) {
    if (exponent & 1) answer *= base;
    base *= base;
    exponent >>= 1;
}
```

Each iteration processes one exponent bit, so the number of iterations is logarithmic in the exponent.

## Safety checklist

- Know the width of the integer type before shifting.
- Do not shift by a negative count or by a count greater than or equal to the type width.
- Prefer unsigned fixed-width values (`std::uint32_t`, `std::uint64_t`) for bit masks.
- Widen before negating the minimum signed integer.
- Distinguish a bit index from a one-based “K-th bit” position.
- State whether inputs are signed, unsigned, positive, or non-negative.
