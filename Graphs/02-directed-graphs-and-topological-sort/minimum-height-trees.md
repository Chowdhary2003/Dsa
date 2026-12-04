# Minimum Height Trees

> **Pattern:** Tree centers · iterative leaf trimming  
> **Section:** [Directed Graphs & Topological Ordering](../02-directed-graphs-and-topological-sort/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

A tree is an undirected graph in which any two vertices are connected by exactly one path. In other words, any connected graph without simple cycles is a tree.

Given a tree of n nodes labelled from 0 to n - 1, and an array of n - 1 edges where edges[i] = [ai, bi] indicates that there is an undirected edge between the two nodes ai and bi in the tree, you can choose any node of the tree as the root. When you select a node x as the root, the result tree has height h. Among all possible rooted trees, those with minimum height (i.e. min(h))  are called minimum height trees (MHTs).

Return a list of all MHTs' root labels. You can return the answer in any order.

The height of a rooted tree is the number of edges on the longest downward path between the root and a leaf.

## Core idea

Repeatedly remove all current leaves from the tree. The final one or two remaining vertices are the centers and therefore the roots of minimum-height trees.

## Complexity

```text
Time Complexity: O(n)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
    if (n == 1) return {0}; // Single node
    if (n == 2) return {0, 1}; // Two nodes, both are roots

    vector<unordered_set<int>> adj(n);
    for (auto& edge : edges) {
        int u = edge[0], v = edge[1];
        adj[u].insert(v);
        adj[v].insert(u);
    }

    // Start with all leaf nodes (degree == 1)
    vector<int> leaves;
    for (int i = 0; i < n; ++i)
        if (adj[i].size() == 1)
            leaves.push_back(i);

    int remaining = n;
    while (remaining > 2) {
        remaining -= leaves.size();
        vector<int> newLeaves;

        for (int leaf : leaves) {
            int neighbor = *adj[leaf].begin(); // Only one neighbor
            adj[neighbor].erase(leaf);         // Remove leaf
            if (adj[neighbor].size() == 1)     // Became a leaf?
                newLeaves.push_back(neighbor);
        }

        leaves = move(newLeaves);
    }

    return leaves;
}
```

## Examples and test cases

<img width="1073" height="1203" alt="Screenshot 2025-07-12 090750" src="https://github.com/user-attachments/assets/d33d0094-8777-4936-a6fb-3144fd09b4a3" />

## Pitfalls and edge cases

- This relies on the input being a tree. Handle n=1 and n=2 separately; do not apply leaf trimming to a general graph.

## Active-recall questions

- [ ] Why are tree centers minimum-height roots?
- [ ] Why can one or two centers remain?
- [ ] What breaks if the graph contains a cycle?

## Related notes

- [Kahn's Algorithm](../02-directed-graphs-and-topological-sort/kahns-algorithm.md)
- [Topological Sort](../02-directed-graphs-and-topological-sort/topological-sort.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
