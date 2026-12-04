# Shortest Path in an Undirected Unweighted Graph (Edge-List Input)

> **Pattern:** BFS · edge-list conversion · unweighted shortest path  
> **Section:** [Shortest-Path Algorithms](../03-shortest-paths/README.md)  
> **Source note:** Original file: Shortest path in DAC.md  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

The source code constructs an undirected adjacency list from an edge list and runs BFS. It is not a shortest-path algorithm for a directed acyclic graph (DAG); the original “DAC” filename was misleading.

## Complexity

```text
Time: O(V + E) to build the adjacency list and run BFS.
Auxiliary space: O(V + E) including the adjacency list; BFS state is O(V).
```

## C++ implementation

```cpp
#include <vector>

#include <queue>

using namespace std;

class Solution {

public:

    vector<int> shortestPath(int N, vector<vector<int>>& edges, int src) {

        // Create an adjacency list to represent the undirected graph

        vector<vector<int>> adj(N);

        // Populate the adjacency list based on the given edges

        for (auto& edge : edges) {

            int u = edge[0];

            int v = edge[1];

            adj[u].push_back(v);

            adj[v].push_back(u);

        }

        // Initialize the distances vector with -1, except for the source node which is set to 0

        vector<int> dist(N, -1);

        dist[src] = 0;

        // Perform breadth-first search (BFS) starting from the source node

        queue<int> q;

        q.push(src);

        while (!q.empty()) {

            int node = q.front();

            q.pop();

            // Traverse all neighbors of the current node

            for (int neighbor : adj[node]) {

                // If the neighbor has not been visited before, update its distance and enqueue it

                if (dist[neighbor] == -1) {

                    dist[neighbor] = dist[node] + 1;

                    q.push(neighbor);

                }

            }

        }

        // Return the distances vector containing the shortest distances from the source node to all other nodes

        return dist;

    }

};
```

## Pitfalls and edge cases

- Use this implementation only for unweighted undirected edges. A weighted DAG needs topological ordering plus edge relaxation; do not use this BFS for that problem.

## Active-recall questions

- [ ] What graph does the code actually build?
- [ ] Why is BFS correct for unweighted edges?
- [ ] How would a weighted DAG shortest-path solution differ?

## Related notes

- [Shortest Path in an Undirected Graph (Adjacency-List Input)](../03-shortest-paths/shortest-path-undirected-adjacency-list.md)
- [Topological Sort](../02-directed-graphs-and-topological-sort/topological-sort.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
