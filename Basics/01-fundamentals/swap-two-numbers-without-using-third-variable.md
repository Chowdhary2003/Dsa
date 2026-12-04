---
topic: Fundamentals
pattern: Bitwise operations
difficulty: beginner
language: C++17
---

# Swap Two Numbers Without Using Third Variable

<small>**Topic:** Fundamentals · **Pattern:** Bitwise operations · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given two variables a and y, swap two variables without using a third variable.

## Core idea

The XOR identity `a ^ b ^ b == a` lets two integral values exchange state without an extra variable. A same-reference guard avoids corrupting an aliased argument.

## C++17 solution

```cpp
#include <type_traits>

template <typename T>
void swapWithoutTemporary(T& a, T& b) noexcept {
    static_assert(std::is_integral_v<T>,
                  "swapWithoutTemporary requires an integral type");
    if (&a == &b) return;

    a ^= b;
    b ^= a;
    a ^= b;
}
```

## Complexity

O(1) time · O(1) auxiliary space.

## Correctness intuition

The XOR identity `a ^ b ^ b == a` lets two integral values exchange state without an extra variable. A same-reference guard avoids corrupting an aliased argument. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Equal values and both references referring to the same object.

**Implementation note:** This is an interview exercise, not the recommended production approach. Prefer `std::swap` in ordinary C++; XOR swapping is less readable and only applies to integral types.

## Examples

### Example 1
```text
Input: a = 2, b = 3
Output: a = 3, b = 2
```

### Example 2
```text
Input: a = 10, b = 10
Output: a = 10, b = 10
```

## Quick revision

Try to answer these without looking at the solution:

- Why is the alias guard necessary?
- Why is `std::swap` usually preferable in real code?

## Related problems

[Find the Largest Number Among Three Numbers](../01-fundamentals/find-the-largest-number-among-three-numbers.md)
