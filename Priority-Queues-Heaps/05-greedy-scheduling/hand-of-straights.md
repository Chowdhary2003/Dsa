---
id: hand-of-straights
topic: 05-greedy-scheduling
pattern: "Greedy frequency map"
difficulty: Medium
language: C++
source-preserved: true
review-status: see CODE-REVIEW.md
---

***Problem:***
```
Alice has some number of cards and she wants to rearrange the cards into groups so that each group is of size groupSize, and consists of groupSize consecutive cards.

Given an integer array hand where hand[i] is the value written on the ith card and an integer groupSize, return true if she can rearrange the cards, or false otherwise.
```



***Complexity:***
```
       Time Complexity: O(n log n)
       Space Complexity: O(n)
```



***Code:***
```cpp
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <iostream>

bool canRearrange(vector<int>& hand, int groupSize) {
    // Edge case: If the number of cards is not divisible by groupSize
    if (hand.size() % groupSize != 0) return false;

    // Count the frequency of each card value
    unordered_map<int, int> freqMap;
    for (int card : hand) {
        freqMap[card]++;
    }

    // Sort the unique card values to try to form consecutive groups
    sort(hand.begin(), hand.end());

    // Try to form groups starting from the smallest card value
    for (int card : hand) {
        if (freqMap[card] > 0) {
            // Try to form a group of consecutive numbers starting from 'card'
            for (int i = 0; i < groupSize; i++) {
                if (freqMap[card + i] <= 0) {
                    return false; // Can't form a consecutive group
                }
                freqMap[card + i]--;
            }
        }
    }

    return true;
}
```


***Testcases:***
```
Input: hand = [1,2,3,6,2,3,4,7,8], groupSize = 3
Output: true
Explanation: Alice's hand can be rearranged as [1,2,3],[2,3,4],[6,7,8]
```

```
Input: hand = [1,2,3,4,5], groupSize = 4
Output: false
Explanation: Alice's hand can not be rearranged into groups of 4.
```


---

## Learning checkpoint

**Pattern:** Greedy frequency map

**Core idea:** Count card frequencies and process card values in ascending order, starting a group at the smallest remaining card.

**Invariant to remember:** When the current smallest card has positive frequency, every value from it through `groupSize-1` must still be available to complete a consecutive group.

**Pitfalls and review notes:** The snippet uses standard-library names without `std::` or a `using` directive. Guard `groupSize <= 0` before modulo if inputs are not guaranteed valid. Sorting the hand mutates the input vector.

**Active-recall question:** Why must each new group start with the smallest card value that still has positive frequency?

**Suggested revision:** Explain the invariant aloud, then reproduce the core heap operations or greedy decision without looking at the saved code.
