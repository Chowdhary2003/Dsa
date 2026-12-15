---
title: "Implement Stack Using Linked List"
category: "01-data-structure-implementations"
pattern: "Linked-list stack"
language: "C++17"
record_type: "problem-note"
---

# Implement Stack Using Linked List

> **Pattern:** Linked-list stack  
> **Study focus:** Keep the top pointer at the head so push and pop remain constant time.

---

## Problem
```
You must implement the Stack data structure using a Singly Linked List.
Create a class named 'Stack' which supports the following operations(all in O(1) time):

getSize: Returns an integer. Gets the current size of the stack

isEmpty: Returns a boolean. Gets whether the stack is empty

push: Returns nothing. Accepts an integer. Puts that integer at the top of the stack

pop: Returns nothing. Removes the top element of the stack. It does nothing if the stack is empty.

getTop: Returns an integer. Gets the top element of the stack. Returns -1 if the stack is empty
```



## Complexity
```
Time Complexity: O(1) 
Space Complexity: O(n)
```


### C++ implementation
```cpp
#include <cstddef>

class Stack {
private:
    struct Node {
        int data;
        Node* next;
        explicit Node(int value) : data(value), next(nullptr) {}
    };

    int size_;
    Node* top_;

public:
    Stack() : size_(0), top_(nullptr) {}
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    ~Stack() {
        while (!isEmpty()) pop();
    }

    int getSize() const { return size_; }
    bool isEmpty() const { return top_ == nullptr; }

    void push(int data) {
        Node* node = new Node(data);
        node->next = top_;
        top_ = node;
        ++size_;
    }

    void pop() {
        if (isEmpty()) return;
        Node* oldTop = top_;
        top_ = top_->next;
        delete oldTop;
        --size_;
    }

    int getTop() const {
        return isEmpty() ? -1 : top_->data;
    }
};
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Linked-list stack** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
