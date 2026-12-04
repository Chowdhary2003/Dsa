# DFS Traversal

> **Pattern:** Traversal · recursion/stack · connected components  
> **Section:** [Foundations & Graph Representation](../00-foundations/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Explore one neighbor as deeply as possible before backtracking. Recursive DFS uses the call stack; iterative DFS uses an explicit stack. Restart from each unvisited vertex to cover a disconnected graph.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for visited state and the recursion stack in the worst case.
```

## C++ implementation

```cpp
vector<int> dfsOfGraph(int V, vector<int> adj[]) {
    // Result vector to store the DFS traversal
    vector<int> res;

    // Boolean array to mark visited vertices
    vector<bool> vis(V, false);

    // DFS function definition
    function<void(int)> dfs = [&](int v) {
        vis[v] = true; // Mark the current vertex as visited
        res.push_back(v); // Add the current vertex to the result

        // Traverse all adjacent vertices of the current vertex
        for (int u : adj[v]) {
            if (!vis[u]) {
                dfs(u); // Recursive DFS call for unvisited adjacent vertex
            }
        }
    };

    // Perform DFS traversal for each unvisited vertex
    for (int v = 0; v < V; ++v) {
        if (!vis[v]) {
            dfs(v);
        }
    }

    return res;
}
```

## Pitfalls and edge cases

- Recursive DFS can overflow the call stack on a deep graph. Mark before recursing, and account for every connected component.

## Active-recall questions

- [ ] How does DFS differ from BFS?
- [ ] What does the outer loop add for a disconnected graph?
- [ ] What is the worst-case recursion depth?

## Related notes

- [BFS Traversal](../00-foundations/bfs-traversal.md)
- [Detect Cycle in an Undirected Graph (DFS)](../00-foundations/detect-cycle-in-an-undirected-graph-dfs.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
