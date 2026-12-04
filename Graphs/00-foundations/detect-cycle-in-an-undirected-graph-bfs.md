# Detect Cycle in an Undirected Graph (BFS)

> **Pattern:** Cycle detection · BFS · parent tracking  
> **Section:** [Foundations & Graph Representation](../00-foundations/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

During BFS, remember the parent of each vertex. An already-visited neighbor that is not the current vertex’s parent reveals an undirected cycle.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for visited state, parent array, and queue.
```

## C++ implementation

```cpp
bool isCycle(int V, vector<vector<int>>& adj) {
    vector<int> parent(V + 1, -1); // Array to store the parent of each visited node
    vector<bool> visited(V + 1, false); // Array to track visited nodes

    for (int i = 1; i <= V; i++) {
        if (!visited[i]) {
            queue<int> q;
            q.push(i);
            visited[i] = true;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                for (int neighbor : adj[node]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        parent[neighbor] = node;
                        q.push(neighbor);
                    }
                    else if (neighbor != parent[node]) {
                        return true; // Cycle found
                    }
                }
            }
        }
    }

    return false; // No cycle found
}
```

## Pitfalls and edge cases

- This source implementation iterates labels `1..V` and allocates `V + 1` entries: it assumes 1-based labels. For 0-based labels, change the bounds and storage. Parallel edges may require edge IDs rather than only a parent vertex.

## Active-recall questions

- [ ] Why is the parent edge not itself a cycle?
- [ ] What changes for 0-based indexing?
- [ ] How would parallel edges affect parent-based detection?

## Related notes

- [Detect Cycle in an Undirected Graph (DFS)](../00-foundations/detect-cycle-in-an-undirected-graph-dfs.md)
- [Detect Cycle in a Directed Graph](../02-directed-graphs-and-topological-sort/detect-cycle-in-a-directed-graph.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
