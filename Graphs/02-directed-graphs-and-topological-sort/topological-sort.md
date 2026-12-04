# Topological Sort

> **Pattern:** DAG · dependency ordering · Kahn’s algorithm  
> **Section:** [Directed Graphs & Topological Ordering](../02-directed-graphs-and-topological-sort/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given a Directed Acyclic Graph (DAG) of V (0 to V-1) vertices and E edges represented as a 2D list of edges[][], where each entry edges[i] = [u, v] denotes a directed edge u -> v. Return the topological sort for the given graph.

       Topological sorting for Directed Acyclic Graph (DAG) is a linear ordering of vertices such that for every directed        edge u -> v, vertex u comes before v in the ordering.

Note: As there are multiple Topological orders possible, you may return any of them. If your returned Topological sort is correct then the output will be true else false.

## Core idea

A topological order places every vertex before all of its outgoing neighbors. Kahn’s algorithm repeatedly emits zero-indegree vertices.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

vector<int> topologicalSort(int V, const vector<vector<int>>& edges) {
    vector<vector<int>> adj(V);
    vector<int> inDegree(V, 0);

    // Build the adjacency list and compute in-degrees
    for (const auto& edge : edges) {
        int u = edge[0], v = edge[1];
        adj[u].push_back(v);
        ++inDegree[v];
    }

    queue<int> q;
    vector<int> topo;

    // Start with nodes having in-degree 0
    for (int i = 0; i < V; ++i) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        topo.push_back(node);

        for (int neighbor : adj[node]) {
            --inDegree[neighbor];
            if (inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    // If not all nodes are in topo, there's a cycle (should not happen for DAG)
    if (topo.size() != V) {
        return {}; // Invalid case for DAG, included for completeness
    }

    return topo;
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/71b3cbf5-6bc1-49cd-8b8f-7de9d7a93800" width="500" />



<img src="https://github.com/user-attachments/assets/5ef6ca61-1434-4eb0-894c-e604ec8ed7cb" width="500" />

## Pitfalls and edge cases

- A topological order exists only for a DAG. The note’s routine assumes valid DAG input; add a processed-count check when cycle detection is required.

## Active-recall questions

- [ ] What property must every directed edge satisfy?
- [ ] Why can a DAG always supply a zero-indegree vertex?
- [ ] How would you detect that no topological order exists?

## Related notes

- [Kahn's Algorithm](../02-directed-graphs-and-topological-sort/kahns-algorithm.md)
- [Alien Dictionary](../02-directed-graphs-and-topological-sort/alien-dictionary.md)
- [Course Schedule II](../02-directed-graphs-and-topological-sort/course-schedule-ii.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
