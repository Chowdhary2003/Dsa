# BFS Traversal

> **Pattern:** Traversal · queue · level order  
> **Section:** [Foundations & Graph Representation](../00-foundations/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Use a FIFO queue. Mark a vertex visited when it is enqueued, not when it is dequeued, so it enters the queue once. In an unweighted graph, BFS explores vertices in nondecreasing distance from the source.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for the visited structure and queue.
```

## C++ implementation

```cpp
#include <vector>

#include <queue>

using namespace std;

vector<int> bfsOfGraph(int V, vector<int> adj[]) {

    vector<int> res; // Result vector to store the BFS traversal

    vector<bool> vis(V, false); // Boolean array to mark visited vertices

    queue<int> q; // Queue for BFS traversal

    vis[0] = true; // Mark the starting vertex as visited

    q.push(0); // Enqueue the starting vertex

    while (!q.empty()) {

        int curr = q.front();

        q.pop();

        res.push_back(curr); // Add the current vertex to the result

        // Traverse all adjacent vertices of the current vertex

        for (int v : adj[curr]) {

            if (!vis[v]) {

                vis[v] = true; // Mark the adjacent vertex as visited

                q.push(v); // Enqueue the adjacent vertex

            }

        }

    }

    return res;

}
```

## Pitfalls and edge cases

- For disconnected graphs, start BFS from every unvisited vertex. A single-source BFS does not visit unreachable components.

## Active-recall questions

- [ ] Why is a queue required?
- [ ] When should `visited[v]` be set?
- [ ] Why does BFS give shortest paths when every edge has equal cost?

## Related notes

- [DFS Traversal](../00-foundations/dfs-traversal.md)
- [Shortest Path in an Undirected Graph (Adjacency-List Input)](../03-shortest-paths/shortest-path-undirected-adjacency-list.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
