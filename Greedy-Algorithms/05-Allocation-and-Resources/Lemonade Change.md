# Lemonade Change

> **Pattern:** Greedy change-making with scarce denominations

## Problem / source context

At a lemonade stand, each lemonade costs $5. Customers are standing in a queue to buy from you and order one at a time (in the order specified by bills). Each customer will only buy one lemonade and pay with either a $5, $10, or $20 bill. You must provide the correct change to each customer so that the net transaction is that the customer pays $5.

Note that you do not have any change in hand at first.

Given an integer array bills where bills[i] is the bill the ith customer pays, return true if you can provide every customer with the correct change, or false otherwise.

## Core idea

Track counts of $5 and $10 bills. For a $10 bill, give one $5. For a $20 bill, prefer a $10 + $5 over three $5 bills because $5 bills are more flexible for future customers.

## Greedy choice and correctness

A $10 bill can only be used as part of change for a $20 customer, while a $5 bill is needed for both $10 and $20 customers. Spending the less flexible $10 first preserves the more flexible $5 bills whenever possible.

## Complexity

Time O(n); auxiliary space O(1).

## Pitfalls and assumptions

Process customers in input order; future bills cannot be used as change for earlier customers. The problem guarantees bills are 5, 10, or 20; the upgraded code returns false for other values.

## C++17 implementation

```cpp
#include <vector>

class Solution {
public:
    bool lemonadeChange(const std::vector<int>& bills) {
        int five = 0;
        int ten = 0;

        for (int bill : bills) {
            if (bill == 5) {
                ++five;
            } else if (bill == 10) {
                if (five == 0) return false;
                --five;
                ++ten;
            } else if (bill == 20) {
                // Prefer 10 + 5; preserve 5-dollar bills when possible.
                if (ten > 0 && five > 0) {
                    --ten;
                    --five;
                } else if (five >= 3) {
                    five -= 3;
                } else {
                    return false;
                }
            } else {
                return false;
            }
        }
        return true;
    }
};
```

## Original examples

```
Input: bills = [5,5,5,10,20]
Output: true
Explanation: 
From the first 3 customers, we collect three $5 bills in order.
From the fourth customer, we collect a $10 bill and give back a $5.
From the fifth customer, we give a $10 bill and a $5 bill.
Since all customers got correct change, we output true.
```

```
Input: bills = [5,5,10,10,20]
Output: false
Explanation: 
From the first two customers in order, we collect two $5 bills.
For the next two customers in order, we collect a $10 bill and give back a $5 bill.
For the last customer, we can not give the change of $15 back because we only have two $10 bills.
Since not every customer received the correct change, the answer is false.
 
```

## Edge cases to rehearse

First customer pays $10; insufficient $5 bills; $20 with one $10 and one $5; $20 with three $5 bills; unknown denomination.

## Active recall

- Why prefer giving $10 + $5 instead of 3 × $5 for a $20 bill?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
