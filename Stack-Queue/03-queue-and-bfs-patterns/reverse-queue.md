---
title: "Reverse Queue"
category: "03-queue-and-bfs-patterns"
pattern: "Queue plus auxiliary stack"
language: "C++17"
record_type: "problem-note"
---

# Reverse Queue

> **Pattern:** Queue plus auxiliary stack  
> **Study focus:** Transfer all queue elements to a stack, then move them back.

---

## Problem
```
You are given a queue of 'N' elements. Your task is to reverse the order of elements present in the queue.
```



## Complexity
```
	Time complexity: O(N)
	Space Complexity: O(N)
```



### C++ implementation
```cpp
#include <queue>
#include <stack>

std::queue<int> reverseQueue(std::queue<int> q) {
    std::stack<int> s;

    // Transfer elements from the queue to the stack
    while (!q.empty()) {
        s.push(q.front());
        q.pop();
    }

    // Transfer elements back from the stack to the queue
    while (!s.empty()) {
        q.push(s.top());
        s.pop();
    }

    return q;  // Return the reversed queue
}
```



## Test cases
```
Sample Input :
1
9
5
10 6 8 12 3

Sample Output :
9 
3 12 8 6 10

Explanation :
For the first test case, the queue has only one element, i.e. 9. So, even after reversing, our queue remains the same.

For the second test case, the queue has elements in the order: 10, 6, 8, 12, 3. Reversing the queue changes the order of elements to - 3, 12, 8, 6, 10.
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Queue plus auxiliary stack** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
