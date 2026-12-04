# Subsets (Power Set)

<sub>Bitmasks · backtracking · combinatorics</sub>

## Problem

Given distinct input values, generate every possible subset, including the empty subset.

## Key idea

Each value has two choices: exclude it or include it. Therefore an input of size `n` has exactly `2^n` subsets.

## Algorithm

The reference implementation uses backtracking: append the current subset, choose each eligible next value, recurse, then undo the choice (backtrack).

## Complexity

`O(n * 2^n)` time to materialize all subsets · `O(n)` auxiliary recursion/current-path space, excluding output

## Edge cases and assumptions

The supplied problem states that input elements are unique. For inputs with duplicates, extra duplicate-skipping logic is needed.

## Revision cues

The recursion tree has one include/exclude decision per value. The output itself is exponential, so exponential total work is unavoidable.

**Self-test:** For `[1, 2, 3]`, verify that there are eight subsets. For an empty input, the only subset is the empty set.

## Reference implementation

C++17 · [Open source file](../../solutions/subsets.hpp) · Included in the [smoke tests](../../tests/smoke_tests.cpp).

## Repository note

The stored implementation is the recursive backtracking approach; output ordering is not treated as significant.
