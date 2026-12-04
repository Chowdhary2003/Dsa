# Minimum Cash Flow

> **Pattern:** Greedy settlement of debtors and creditors

## Problem / source context

> **Source gap:** The original note did not include a formal problem statement. The context below is inferred from the supplied function and has not been replaced with an external problem statement.

The implementation computes each participant's net balance from a money-transfer matrix, sorts the balances, and repeatedly settles the smallest debtor/creditor pair to calculate the minimum total cash flow. This description is inferred from the function logic; the original problem statement was not present in the C++ file.

## Core idea

Compute each participant's net balance (incoming minus outgoing), sort balances, then repeatedly settle the most negative balance against the most positive balance by the smaller absolute amount.

## Greedy choice and correctness

Each person's net balance is fixed by the input matrix. Matching a debtor directly with a creditor for the smaller outstanding amount settles that portion without creating a circular transfer. Repeating this preserves every remaining net balance and achieves a settlement whose total transferred amount equals the sum of positive net balances (assuming all balances are settled directly).

## Complexity

Time O(n² + n log n): matrix scan plus sorting and at most O(n) settlements; space O(n) for balances.

## Pitfalls and assumptions

The original problem statement was absent; the explanation is inferred from the implementation. Matrix entries are assumed non-negative and the total flow must fit the function's int return type. This greedy settlement minimizes the number of pairwise transfers under the stated net-balance model, not necessarily the sum of transaction amounts in every possible variant.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

// money[i][j] is the amount person i owes/person j receives.
// The original problem statement was not included; this contract is inferred.
int minCashFlow(const std::vector<std::vector<int>>& money, int n) {
    if (n <= 1) return 0;
    if (static_cast<int>(money.size()) < n) return 0;

    std::vector<long long> balance(n, 0);

    for (int from = 0; from < n; ++from) {
        if (static_cast<int>(money[from].size()) < n) return 0;
        for (int to = 0; to < n; ++to) {
            balance[to] += money[from][to];
            balance[from] -= money[from][to];
        }
    }

    std::sort(balance.begin(), balance.end());

    int left = 0;
    int right = n - 1;
    long long cashFlow = 0;

    while (left < right) {
        if (balance[left] == 0) {
            ++left;
            continue;
        }
        if (balance[right] == 0) {
            --right;
            continue;
        }

        const long long payment =
            std::min(-balance[left], balance[right]);

        cashFlow += payment;
        balance[left] += payment;
        balance[right] -= payment;

        if (balance[left] == 0) ++left;
        if (balance[right] == 0) --right;
    }

    // The common judge signature returns int; inputs must keep the result in range.
    return static_cast<int>(cashFlow);
}
```

## Original examples

_No original test cases were included in the source note. Add judge samples here when available._

## Edge cases to rehearse

One participant; all balances zero; one debtor and one creditor; several debtors and creditors; balanced matrix.

## Active recall

- Why is a participant's net balance incoming minus outgoing? Why does each settlement eliminate at least one non-zero balance?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
