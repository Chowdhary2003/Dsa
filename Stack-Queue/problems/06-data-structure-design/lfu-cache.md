---
title: "LFU Cache"
category: "06-data-structure-design"
pattern: "Frequency buckets plus recency lists"
language: "C++17"
record_type: "problem-note"
---

# LFU Cache

> **Pattern:** Frequency buckets plus recency lists  
> **Study focus:** Track key-to-value/frequency, frequency-to-recency-list, and the current minimum frequency.

---

## Problem
```
Design and implement a data structure for a Least Frequently Used (LFU) cache.

Implement the LFUCache class:
- LFUCache(int capacity) Initializes the object with the capacity of the data structure.
- int get(int key) Gets the value of the key if the key exists in the cache. Otherwise, returns -1.
- void put(int key, int value) Update the value of the key if present, or inserts the key if not already present. When the cache reaches its capacity, it should invalidate and remove the least frequently used key before inserting a new item. For this problem, when there is a tie (i.e., two or more keys with the same frequency), the least recently used key would be invalidated.

To determine the least frequently used key, a use counter is maintained for each key in the cache. The key with the smallest use counter is the least frequently used key.

When a key is first inserted into the cache, its use counter is set to 1 (due to the put operation). The use counter for a key in the cache is incremented either a get or put operation is called on it.

The functions get and put must each run in O(1) average time complexity.
```



## Complexity
```
       Time Complexity: get: O(1) average, put: O(1) average
       Space Complexity: O(capacity)
```



### C++ implementation
```cpp
#include <unordered_map>
#include <list>
#include <iostream>
#include <utility>

class LFUCache {
private:
    int capacity;
    int minFreq;
    std::unordered_map<int, std::pair<int, int>> keyMap;  // key -> {value, frequency}
    std::unordered_map<int, std::list<int>> freqMap;       // freq -> list of keys with that freq
    std::unordered_map<int, std::list<int>::iterator> iterMap;  // key -> iterator to its position in the list

public:
    LFUCache(int capacity) : capacity(capacity), minFreq(0) {}

    int get(int key) {
        if (keyMap.find(key) == keyMap.end()) {
            return -1;  // Key not found
        }

        // Update the frequency of the key
        int value = keyMap[key].first;
        int freq = keyMap[key].second;

        // Move the key to the next frequency list
        freqMap[freq].erase(iterMap[key]);
        freqMap[freq + 1].push_front(key);
        iterMap[key] = freqMap[freq + 1].begin();

        // Update key's frequency in the keyMap
        keyMap[key].second++;

        // Update the minFreq if needed
        if (freqMap[minFreq].empty()) {
            minFreq++;
        }

        return value;
    }

    void put(int key, int value) {
        if (capacity == 0) return;  // Can't add to a cache with zero capacity

        if (keyMap.find(key) != keyMap.end()) {
            // Key exists, update its value and frequency
            keyMap[key].first = value;
            get(key);  // This will update its frequency and move it to the correct list
            return;
        }

        // If cache is full, evict the least frequently used key
        if (keyMap.size() == capacity) {
            int evictKey = freqMap[minFreq].back();
            keyMap.erase(evictKey);
            iterMap.erase(evictKey);
            freqMap[minFreq].pop_back();
        }

        // Insert the new key into the cache
        keyMap[key] = {value, 1};
        freqMap[1].push_front(key);
        iterMap[key] = freqMap[1].begin();
        minFreq = 1;  // Reset the minFreq to 1 after insertion
    }
};
```


## Test cases
```
Input
["LFUCache", "put", "put", "get", "put", "get", "get", "put", "get", "get", "get"]
[[2], [1, 1], [2, 2], [1], [3, 3], [2], [3], [4, 4], [1], [3], [4]]
Output
[null, null, null, 1, null, -1, 3, null, -1, 3, 4]

Explanation
// cnt(x) = the use counter for key x
// cache=[] will show the last used order for tiebreakers (leftmost element is  most recent)
LFUCache lfu = new LFUCache(2);
lfu.put(1, 1);   // cache=[1,_], cnt(1)=1
lfu.put(2, 2);   // cache=[2,1], cnt(2)=1, cnt(1)=1
lfu.get(1);      // return 1
                 // cache=[1,2], cnt(2)=1, cnt(1)=2
lfu.put(3, 3);   // 2 is the LFU key because cnt(2)=1 is the smallest, invalidate 2.
                 // cache=[3,1], cnt(3)=1, cnt(1)=2
lfu.get(2);      // return -1 (not found)
lfu.get(3);      // return 3
                 // cache=[3,1], cnt(3)=2, cnt(1)=2
lfu.put(4, 4);   // Both 1 and 3 have the same cnt, but 1 is LRU, invalidate 1.
                 // cache=[4,3], cnt(4)=1, cnt(3)=2
lfu.get(1);      // return -1 (not found)
lfu.get(3);      // return 3
                 // cache=[3,4], cnt(4)=1, cnt(3)=3
lfu.get(4);      // return 4
                 // cache=[4,3], cnt(4)=2, cnt(3)=3
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Frequency buckets plus recency lists** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
- [ ] Can I identify which operations must update recency/frequency and exactly when eviction occurs?
