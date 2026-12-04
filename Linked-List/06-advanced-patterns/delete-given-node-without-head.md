---
id: "delete-given-node-without-head"
title: "Delete a Node Without Access to the Head"
category: "advanced-patterns"
pattern: "copy successor value and bypass successor"
difficulty: "Intermediate"
time_complexity: "O(1)"
auxiliary_space: "O(1)"
review_status: "needs-local-validation"
tags: "deletion, successor-copy, constraint-based"
---
***Problem:***
```
There is a singly-linked list head and we want to delete a node node in it.

You are given the node to be deleted node. You will not be given access to the first node of head.

All the values of the linked list are unique, and it is guaranteed that the given node node is not the last node in the linked list.

Delete the given node. Note that by deleting the node, we do not mean removing it from memory. We mean:
- The value of the given node should not exist in the linked list.
- The number of nodes in the linked list should decrease by one.
- All the values before node should be in the same order.
- All the values after node should be in the same order.
```



***Complexity:***
```
       Time Complexity: O(1)
       Space Complexity: O(1)
```



***Code:***
```cpp
struct ListNode {
    int val;
    ListNode* next;
    ListNode(int x) : val(x), next(nullptr) {}
};

void deleteNode(ListNode* node) {
    // Precondition: node is not the last node
    // Copy the value from the next node
    node->val = node->next->val;
    // Keep pointer to next node
    ListNode* nodeToDelete = node->next;
    // Bypass the next node
    node->next = node->next->next;
    // Delete the bypassed node to free memory (optional, but good practice)
    delete nodeToDelete;
}
```


***Testcases:***
```
Input: head = [4,5,1,9], node = 5
Output: [4,1,9]
Explanation: You are given the second node with value 5, the linked list should become 4 -> 1 -> 9 after calling your function.
```

```
Input: head = [4,5,1,9], node = 1
Output: [4,5,9]
Explanation: You are given the third node with value 1, the linked list should become 4 -> 5 -> 9 after calling your function.
```
