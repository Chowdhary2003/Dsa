---
title: "Implement Stack Using One Queue"
category: "01-data-structure-implementations"
pattern: "Stack via one queue"
language: "C++17"
record_type: "problem-note"
---

# Implement Stack Using One Queue

> **Pattern:** Stack via one queue  
> **Study focus:** Rotate the queue after each push so the newest value remains at the front.

---

## Problem

Implement a stack using a single queue. The class supports push, pop, top, and empty operations while arranging the queue so its front element is the current stack top.

> **Note:** This problem description was inferred from the supplied C++ implementation; the original problem statement was not included in the archive.

## Complexity

- **push:** O(n).
- **pop, top, empty:** O(1).
- **Space:** O(n) total for stored elements; O(1) auxiliary space.

## C++ Solution

```cpp
/*

push: O(n); pop/top/empty: O(1)
Total space: O(n) for stored elements; auxiliary space: O(1)

*/

#include <queue>
#include <stdexcept>

class MyStack {
public:
    MyStack() {
        // Constructor: no special initialization needed beyond the default.
    }
    
private:
    std::queue<int> q;

public:
    
    void push(int x) {
        // Add the new element to the queue.
        q.push(x);
        // Rotate the queue so that the new element is at the front.                             
        for (int i = 0; i < q.size() - 1; i++) {
            q.push(q.front());  // Move the front element to the back.
            q.pop();            // Remove the front element.
        }
    }
    
    int pop() {
        // Remove the element at the front of the queue (LIFO order).
        if (q.empty()) throw std::underflow_error("Stack is empty");
        int topElement = q.front();
        q.pop();
        return topElement;
    }
    
    int top() {
        // Return the element at the front of the queue without removing it.
        if (q.empty()) throw std::underflow_error("Stack is empty");
        return q.front();
    }
    
    bool empty() {
        // Check if the queue is empty.
        return q.empty();
    }
};
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Stack via one queue** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
