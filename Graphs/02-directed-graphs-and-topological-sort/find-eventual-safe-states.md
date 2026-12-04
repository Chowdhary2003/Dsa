# Find Eventual Safe States

> **Pattern:** Directed graph · DFS coloring  
> **Section:** [Directed Graphs & Topological Ordering](../02-directed-graphs-and-topological-sort/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There is a directed graph of n nodes with each node labeled from 0 to n - 1. The graph is represented by a 0-indexed 2D integer array graph where graph[i] is an integer array of nodes adjacent to node i, meaning there is an edge from node i to each node in graph[i].

A node is a terminal node if there are no outgoing edges. A node is a safe node if every possible path starting from that node leads to a terminal node (or another safe node).

Return an array containing all the safe nodes of the graph. The answer should be sorted in ascending order.

## Core idea

A node is safe if every outgoing path eventually reaches a terminal node. DFS coloring distinguishes unvisited, visiting (cycle path), and safe nodes.

## Complexity

```text
Time: O(V + E)
Auxiliary space: O(V) for state and recursion stack.
```

## C++ implementation

```cpp
#include <vector>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> result;
        vector<int> state(n, 0);  // 0 = unvisited, 1 = visiting, 2 = safe
        
        // Helper function to perform DFS
        function<bool(int)> dfs = [&](int node) {
            if (state[node] > 0) {
                return state[node] == 2;  // If it's already visited, return whether it's safe
            }
            
            state[node] = 1;  // Mark as visiting
            
            for (int neighbor : graph[node]) {
                if (!dfs(neighbor)) {
                    return false;  // If any neighbor leads to an unsafe node, mark as unsafe
                }
            }
            
            state[node] = 2;  // Mark as safe
            return true;
        };
        
        // Run DFS for each node
        for (int i = 0; i < n; ++i) {
            if (dfs(i)) {
                result.push_back(i);
            }
        }
        
        // The result is naturally ordered by increasing node index, so we can return it directly.
        return result;
    }
};
```

## Examples and test cases

![Screenshot 2025-05-19 201207](https://github.com/user-attachments/assets/0fc41d7c-c661-43c4-b2f4-436bd680b8e5)

## Pitfalls and edge cases

- The provided source omitted `<functional>` and `using namespace std`/`std::` qualifications despite using `function` and standard types; these are fixed in the stored snippet. Unsafe nodes remain in the visiting state, which is sufficient for this DFS logic but can be clearer with an explicit unsafe state.

## Active-recall questions

- [ ] How does a path into a cycle become unsafe?
- [ ] Why is a terminal node safe?
- [ ] What does state 2 represent?

## Related notes

- [Detect Cycle in a Directed Graph](../02-directed-graphs-and-topological-sort/detect-cycle-in-a-directed-graph.md)
- [Topological Sort](../02-directed-graphs-and-topological-sort/topological-sort.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
