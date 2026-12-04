// Problem: Frog Jump
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/frog-jump.md.
// This is a judge-style snippet: add a main() or platform wrapper when running locally.

#include <algorithm>
#include <array>
#include <cmath>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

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
