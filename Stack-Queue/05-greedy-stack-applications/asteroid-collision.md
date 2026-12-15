---
title: "Asteroid Collision"
category: "05-greedy-stack-applications"
pattern: "Collision simulation with a stack"
language: "C++17"
record_type: "problem-note"
---

# Asteroid Collision

> **Pattern:** Collision simulation with a stack  
> **Study focus:** Track surviving objects; only a positive value followed by a negative value can collide.

---

## Problem
```
We are given an array asteroids of integers representing asteroids in a row. The indices of the asteriod in the array represent their relative position in space.

For each asteroid, the absolute value represents its size, and the sign represents its direction (positive meaning right, negative meaning left). Each asteroid moves at the same speed.

Find out the state of the asteroids after all collisions. If two asteroids meet, the smaller one will explode. If both are the same size, both will explode. Two asteroids moving in the same direction will never meet.
```



## Complexity
```
       Time Complexity: O(n)
       Space Complexity: O(n)
```



### C++ implementation
```cpp
#include <vector>

std::vector<int> asteroidCollision(const std::vector<int>& asteroids) {
    std::vector<int> survivors;

    for (int asteroid : asteroids) {
        bool destroyed = false;

        while (!survivors.empty() && asteroid < 0 && survivors.back() > 0) {
            const long long incomingSize = -static_cast<long long>(asteroid);
            if (survivors.back() < incomingSize) {
                survivors.pop_back();
            } else if (survivors.back() == incomingSize) {
                survivors.pop_back();
                destroyed = true;
                break;
            } else {
                destroyed = true;
                break;
            }
        }

        if (!destroyed) survivors.push_back(asteroid);
    }

    return survivors;
}
```


## Test cases
```
Input: asteroids = [5,10,-5]
Output: [5,10]
Explanation: The 10 and -5 collide resulting in 10. The 5 and 10 never collide.
```

```
Input: asteroids = [8,-8]
Output: []
Explanation: The 8 and -8 collide exploding each other.
```

```
Input: asteroids = [10,2,-5]
Output: [10]
Explanation: The 2 and -5 collide resulting in -5. The 10 and -5 collide resulting in 10.
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Collision simulation with a stack** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
