---
id: "add-two-numbers"
title: "Add Two Numbers"
category: "advanced-patterns"
pattern: "digit-wise addition with carry"
difficulty: "Intermediate"
time_complexity: "O(max(n, m))"
auxiliary_space: "O(max(n, m)) output nodes"
review_status: "needs-local-validation"
tags: "arithmetic, carry, dummy-node"
---
***Problem:***
```
You are given two non-empty linked lists representing two non-negative integers. The digits are stored in reverse order, and each of their nodes contains a single digit. Add the two numbers and return the sum as a linked list.

You may assume the two numbers do not contain any leading zero, except the number 0 itself.
```



***Complexity:***
```
       Time Complexity: O(max(N, M))
       Space Complexity: O(max(N, M))
```



***Code:***
```cpp
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

class Solution {
public:
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode dummy(0);               // Dummy head to simplify additions
        ListNode* current = &dummy;
        int carry = 0;

        while (l1 || l2 || carry) {
            int sum = carry;             // Start with carry from last iteration
            if (l1) {
                sum += l1->val;
                l1 = l1->next;
            }
            if (l2) {
                sum += l2->val;
                l2 = l2->next;
            }

            carry = sum / 10;            // Compute carry for next digit
            current->next = new ListNode(sum % 10);  // Create new node with digit
            current = current->next;
        }

        return dummy.next;              // Return the sum list skipping dummy
    }
};
```


***Testcases:***
```
Input: l1 = [2,4,3], l2 = [5,6,4]
Output: [7,0,8]
Explanation: 342 + 465 = 807.
```

```
Input: l1 = [9,9,9,9,9,9,9], l2 = [9,9,9,9]
Output: [8,9,9,9,0,0,0,1]
```
