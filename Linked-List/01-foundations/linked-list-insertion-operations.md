---
id: "linked-list-insertion-operations"
title: "Inserting a Node"
category: "foundations"
pattern: "head/tail/after-node insertion"
difficulty: "Beginner"
time_complexity: "O(1) at head or after a known node; O(n) at tail without a tail pointer"
auxiliary_space: "O(1) auxiliary per insertion"
review_status: "smoke-tested-c++17"
tags: "insertion, head, tail, pointer rewiring"
---
# Inserting a Node

## Problem

Given the head of a singly linked list and a value `x`, insert `x` at the end of the linked list and return the modified head.

## Complexity

| Operation | Time | Auxiliary space |
|---|---:|---:|
| Insert at head | O(1) | O(1) |
| Insert at tail without a tail pointer | O(n) | O(1) |
| Insert at tail with a maintained tail pointer | O(1) | O(1) |
| Insert after a known node | O(1) | O(1) |

The new node itself is output storage and is not counted as auxiliary space.

## Reference implementations

The snippets below assume `ListNode` has a constructor that accepts a value and initializes `next` to `nullptr`.

### Insert at the beginning

```cpp
ListNode* insertAtBeginning(ListNode* head, int value) {
    ListNode* newNode = new ListNode(value);
    newNode->next = head;
    return newNode;
}
```

### Insert at the end — no tail pointer

```cpp
ListNode* insertAtEnd(ListNode* head, int value) {
    ListNode* newNode = new ListNode(value);
    if (!head) return newNode;

    ListNode* current = head;
    while (current->next) {
        current = current->next;
    }
    current->next = newNode;
    return head;
}
```

### Insert at the end — maintain a tail pointer

This version is O(1) only when `tail` is already maintained and kept in sync with `head` after every insertion and deletion.

```cpp
void insertAtEnd(ListNode*& head, ListNode*& tail, int value) {
    ListNode* newNode = new ListNode(value);
    if (!head) {
        head = tail = newNode;
        return;
    }

    tail->next = newNode;
    tail = newNode;
}
```

### Insert after a known node

```cpp
bool insertAfter(ListNode* previous, int value) {
    if (!previous) return false;

    ListNode* newNode = new ListNode(value);
    newNode->next = previous->next;
    previous->next = newNode;
    return true;
}
```

## Test cases for insertion at the end

```text
Input: LinkedList = 1->2->3->4->5, x = 6
Output: 1->2->3->4->5->6
```

```text
Input: LinkedList = 5->4, x = 1
Output: 5->4->1
```

## Quick revision

- **Invariant:** The existing list remains reachable while the new node is linked at the chosen position.
- **Recall prompt:** Which operation becomes O(1) when a valid tail pointer is maintained?
- **Edge cases:** Empty list, one node, and insertion after the current tail.
