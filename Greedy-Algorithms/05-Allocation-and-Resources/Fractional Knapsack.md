# Fractional Knapsack

> **Pattern:** Greedy by value-to-weight ratio

## Problem / source context

You have n items; the i-th item has value val[i] and weight wt[i].
A knapsack can carry at most capacity units of weight.

You may take any fraction of an item (i.e. split items).
Return the maximum total value that can be placed in the knapsack, rounded to exactly 6 decimal places.

## Core idea

Sort items by descending value/weight. Take each whole item while it fits; otherwise take the fraction that fills the remaining capacity.

## Greedy choice and correctness

For any fixed amount of weight, taking available weight from the item with the highest value density yields at least as much value as taking it from a lower-density item. Repeated exchanges transform an optimal solution into this density-ordered solution.

## Complexity

Time O(n log n); auxiliary space O(n) for the item copy plus sorting stack.

## Pitfalls and assumptions

This greedy rule works because fractions are allowed; it does not solve 0/1 knapsack. The source's early capacity break skipped positive zero-weight items when capacity was zero; the upgraded loop handles zero-weight items first. Inputs are assumed to have matching value/weight lengths and non-negative weights.

## C++17 implementation

```cpp
#include <algorithm>
#include <limits>
#include <vector>

struct Item {
    double value;
    double weight;

    double ratio() const {
        if (weight == 0.0) {
            return value > 0.0
                ? std::numeric_limits<double>::infinity()
                : 0.0;
        }
        return value / weight;
    }
};

double fractionalKnapsack(const std::vector<double>& values,
                          const std::vector<double>& weights,
                          double capacity) {
    if (values.size() != weights.size() || capacity < 0.0) return 0.0;

    std::vector<Item> items;
    items.reserve(values.size());
    for (std::size_t i = 0; i < values.size(); ++i) {
        if (weights[i] < 0.0) return 0.0; // Invalid input for this model.
        items.push_back({values[i], weights[i]});
    }

    std::sort(items.begin(), items.end(),
              [](const Item& a, const Item& b) {
                  return a.ratio() > b.ratio();
              });

    double totalValue = 0.0;
    double remainingCapacity = capacity;

    for (const Item& item : items) {
        // Zero-weight positive-value items can be taken even at zero capacity.
        if (item.weight == 0.0) {
            if (item.value > 0.0) totalValue += item.value;
            continue;
        }

        if (remainingCapacity <= 0.0) break;
        if (item.value <= 0.0) continue;

        const double weightTaken = std::min(item.weight, remainingCapacity);
        totalValue += item.ratio() * weightTaken;
        remainingCapacity -= weightTaken;
    }

    return totalValue;
}
```

For a console driver that must display exactly six digits after the decimal point, format the returned value at the call site:

`std::cout << std::fixed << std::setprecision(6) << answer;`

The driver needs `<iostream>` and `<iomanip>`; the reusable function itself returns a `double`.

## Original examples

```
Input: val = [60,100,120], wt = [10,20,30], capacity = 50
Output: 240.000000
Explanation:
 • Take item 0 (w=10, v=60)
 • Take item 1 (w=20, v=100)
 • Take 2⁄3 of item 2 (w=20, v=80)
Total value = 60 + 100 + 80 = 240
```

```
Input: val = [60,100], wt = [10,20], capacity = 50
Output: 160.000000
Explanation: Both items fit entirely (total weight 30 ≤ 50).
```

## Edge cases to rehearse

Zero capacity; item exactly fills capacity; fractional final item; zero-weight positive-value item; all items fit; mismatched input lengths.

## Active recall

- Why does value/weight determine the order? Why does the same greedy choice fail for 0/1 knapsack?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
