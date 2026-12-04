# Shortest Path in an Undirected Graph (Adjacency-List Input)

> **Pattern:** BFS · unweighted shortest path  
> **Section:** [Shortest-Path Algorithms](../03-shortest-paths/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Run BFS from the source on the supplied adjacency list. The first assigned distance to each vertex is the minimum number of edges from the source.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for distance state and queue, excluding the input adjacency list.
```

## C++ implementation

```cpp
class Solution {

public:

    vector<int> shortestPath(vector<vector<int>>& graph, int src) {

        int n = graph.size();

        vector<int> dist(n, -1);  // Initialize distances as -1 (unreachable)

        dist[src] = 0;  // Distance from source to itself is 0

        queue<int> q;

        q.push(src);

        while (!q.empty()) {

            int node = q.front();

            q.pop();

            for (int neighbor : graph[node]) {

                if (dist[neighbor] == -1) {  // Check if neighbor is unreachable

                    dist[neighbor] = dist[node] + 1;  // Update the distance to neighbor

                    q.push(neighbor);  // Add neighbor to the queue for further traversal

                }

            }

        }

        return dist;  // Return the array of shortest distances

    }

};
```

## Pitfalls and edge cases

- The method returns `-1` for unreachable vertices. This assumes all edges have equal unit cost; use Dijkstra for nonnegative weighted graphs.

## Active-recall questions

- [ ] Why is BFS optimal for unit-weight edges?
- [ ] How are unreachable vertices represented?
- [ ] When would Dijkstra be required?

## Related notes

- [Shortest Path in an Undirected Unweighted Graph (Edge-List Input)](../03-shortest-paths/shortest-path-undirected-unweighted-edge-list.md)
- [BFS Traversal](../00-foundations/bfs-traversal.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
