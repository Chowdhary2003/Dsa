# Frog Jump

> **Pattern family:** One-dimensional DP and linear state  
> **Reference implementation:** [`frog-jump.cpp`](../../solutions/01-one-dimensional-dp/frog-jump.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

***Problem:***
```
A frog is crossing a river. The river is divided into some number of units, and at each unit, there may or may not exist a stone. The frog can jump on a stone, but it must not jump into the water.

Given a list of stones positions (in units) in sorted ascending order, determine if the frog can cross the river by landing on the last stone. Initially, the frog is on the first stone and assumes the first jump must be 1 unit.

If the frog's last jump was k units, its next jump must be either k - 1, k, or k + 1 units. The frog can only jump in the forward direction.
```



***Complexity:***
```
       Time Complexity: O(n²)
       Space Complexity: O(n²)
```



***Code:***
```cpp
#include <vector>
#include <unordered_set>
#include <unordered_map>
#include <tuple>

using namespace std;

class Solution {
public:
    bool canCross(vector<int>& stones) {
        if (stones[1] != 1) return false; // First jump must be 1

        unordered_set<int> stoneSet(stones.begin(), stones.end());
        unordered_map<pair<int, int>, bool, pair_hash> memo;
        int target = stones.back();
        
        return dfs(1, 1, target, stoneSet, memo);
    }

private:
    // Hash function for pair<int, int>
    struct pair_hash {
        size_t operator()(const pair<int, int>& p) const {
            return hash<int>{}(p.first) ^ (hash<int>{}(p.second) << 1);
        }
    };

    bool dfs(int pos, int jump, int target, 
             const unordered_set<int>& stoneSet,
             unordered_map<pair<int, int>, bool, pair_hash>& memo) {
        
        if (pos == target) return true;
        if (stoneSet.find(pos) == stoneSet.end()) return false;

        auto state = make_pair(pos, jump);
        if (memo.count(state)) return memo[state];

        for (int nextJump : {jump - 1, jump, jump + 1}) {
            if (nextJump > 0) {
                int nextPos = pos + nextJump;
                if (stoneSet.count(nextPos) && dfs(nextPos, nextJump, target, stoneSet, memo)) {
                    return memo[state] = true;
                }
            }
        }

        return memo[state] = false;
    }
};
```


***Testcases:***
```
Input: stones = [0,1,3,5,6,8,12,17]
Output: true
Explanation: The frog can jump to the last stone by jumping 1 unit to the 2nd stone, then 2 units to the 3rd stone, then 2 units to the 4th stone, then 3 units to the 6th stone, 4 units to the 7th stone, and 5 units to the 8th stone.
```

```
Input: stones = [0,1,2,3,4,8,9,11]
Output: false
Explanation: There is no way to jump to the last stone as the gap between the 5th and 6th stone is too large.
```
