# Bellman–Ford Algorithm

> **Pattern:** Single-source shortest path · negative weights  
> **Section:** [Shortest-Path Algorithms](../03-shortest-paths/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an weighted graph with V vertices numbered from 0 to V-1 and E edges, represented by a 2d array edges[][], where edges[i] = [u, v, w] represents a direct edge from node u to v having w edge weight. You are also given a source vertex src.

Your task is to compute the shortest distances from the source to all other vertices. If a vertex is unreachable from the source, its distance should be marked as 108. Additionally, if the graph contains a negative weight cycle, return [-1] to indicate that shortest paths cannot be reliably computed.

## Core idea

Relax every edge up to V−1 times. A further improving relaxation from a reachable vertex proves a reachable negative-weight cycle.

## Complexity

```text
Time Complexity: O(V * E)
       Space Complexity: O(V)
```

## C++ implementation

```cpp
#include <vector>
#include <limits>

using namespace std;

vector<int> shortestPaths(int V, vector<vector<int>>& edges, int src) {
    const int INF = 100000000;  // Use 100 million as unreachable distance
    vector<int> dist(V, INF);
    dist[src] = 0;

    // Relax edges V-1 times
    for (int i = 1; i <= V - 1; ++i) {
        bool updated = false;
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        // Early stop if no update in this iteration
        if (!updated) break;
    }

    // Check for negative weight cycles
    for (auto& edge : edges) {
        int u = edge[0], v = edge[1], w = edge[2];
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return {-1}; // Negative cycle detected
        }
    }

    return dist;
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/8c396787-29fe-4f9c-a2dd-3e924eb3d098" width="500" />

---

<img src="https://github.com/user-attachments/assets/2c2f21f6-90bb-464c-bc9b-bad6bc78dfe9" width="500" />

## Pitfalls and edge cases

- Only relax from finite-distance vertices. The source code uses a fixed `INF = 100000000`; ensure constraints cannot collide with that sentinel or overflow `int`.

## Active-recall questions

- [ ] Why are V−1 passes enough without negative cycles?
- [ ] Why is a final pass needed?
- [ ] Why must unreachable vertices be skipped?

## Related notes

- [Floyd–Warshall Algorithm](../03-shortest-paths/floyd-warshall-algorithm.md)
- [Cheapest Flights Within K Stops](../03-shortest-paths/cheapest-flights-within-k-stops.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
