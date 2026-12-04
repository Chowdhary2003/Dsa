# Implement Deque

> **Pattern:** Circular buffer / deque data structure  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Implement a fixed-capacity deque that supports insertion and removal at both ends, retrieving the front and rear elements, and checking whether the deque is empty or full. (Problem description inferred from the class interface and implementation.)

## When to recognize this pattern

Support insertion and removal at both ends in a fixed-capacity deque.

## Core idea

Store elements in a circular array. Move front backward or rear forward with modular arithmetic; when one element remains and is removed, restore the empty sentinel state.

## Window / data-structure invariant

When non-empty, front and rear identify the first and last occupied slots; each index wraps around within [0, capacity-1].

## Worked example

With capacity 3: pushRear(10), pushRear(20), popFront() returns 10; pushFront(5) wraps front to the last slot; the logical order is [5,20].

## Complexity

O(1) worst-case time per operation; O(capacity) storage.

## Implementation

```cpp
#include <vector>
using namespace std;

class Deque {
private:
    vector<int> elements;
    int front, rear, capacity;

public:
    Deque(int size) : front(-1), rear(-1), capacity(size > 0 ? size : 0) {
        elements.resize(capacity);
    }

    bool pushFront(int x) {
        if (isFull()) return false;
        if (isEmpty()) front = rear = 0;
        else front = (front - 1 + capacity) % capacity;
        elements[front] = x;
        return true;
    }

    bool pushRear(int x) {
        if (isFull()) return false;
        if (isEmpty()) front = rear = 0;
        else rear = (rear + 1) % capacity;
        elements[rear] = x;
        return true;
    }

    int popFront() {
        if (isEmpty()) return -1;
        int item = elements[front];
        if (front == rear) front = rear = -1;
        else front = (front + 1) % capacity;
        return item;
    }

    int popRear() {
        if (isEmpty()) return -1;
        int item = elements[rear];
        if (front == rear) front = rear = -1;
        else rear = (rear - 1 + capacity) % capacity;
        return item;
    }

    int getFront() const {
        return isEmpty() ? -1 : elements[front];
    }

    int getRear() const {
        return isEmpty() ? -1 : elements[rear];
    }

    bool isEmpty() const {
        return front == -1;
    }

    bool isFull() const {
        return capacity == 0 || (front == 0 && rear == capacity - 1) || (front == rear + 1);
    }
};
```

## Edge cases and assumptions

Capacity must be positive for insertion. The original code did not safely handle a zero/negative capacity; the constructor now normalizes non-positive sizes to zero and insertion reports failure. Returning -1 for empty is ambiguous if -1 is a valid stored value; a production API should use optional/boolean-plus-output semantics.

## Original examples

The uploaded note did not include explicit test cases. Add at least one normal case and one boundary case when practising this problem.

## Active-recall prompts

- [ ] Why is modular arithmetic used?
- [ ] What state represents empty?
- [ ] Why is returning -1 potentially ambiguous?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
