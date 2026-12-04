# Detect Cycle in an Undirected Graph (DFS)

> **Pattern:** Cycle detection · DFS · parent tracking  
> **Section:** [Foundations & Graph Representation](../00-foundations/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

DFS each component. If a neighbor is already visited and is not the current node’s parent, the undirected graph contains a cycle.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for visited state and recursion stack.
```

## C++ implementation

```cpp
// Depth-first search to check for a cycle

bool dfs(vector<vector<int>>& graph, vector<bool>& visited, int vertex, int parent) {

    visited[vertex] = true;

    // Traverse neighbors of the current vertex

    for (int neighbor : graph[vertex]) {

        if (!visited[neighbor]) {

            // Recursive call to visit unvisited neighbors

            if (dfs(graph, visited, neighbor, vertex))

                return true;

        }

        else if (neighbor != parent) {

            // If a neighbor is visited and not the parent, it indicates a cycle

            return true;

        }

    }

    return false;

}

// Function to check if a cycle exists in the graph

bool hasCycle(vector<vector<int>>& graph) {

    int n = graph.size();

    vector<bool> visited(n, false);

    // Iterate through each vertex and perform DFS if not visited

    for (int vertex = 0; vertex < n; ++vertex) {

        if (!visited[vertex]) {

            // Call DFS for each unvisited vertex

            if (dfs(graph, visited, vertex, -1))

                return true;

        }

    }

    return false;

}
```

## Pitfalls and edge cases

- This is for an undirected graph. Directed-cycle detection needs recursion-stack or three-state logic; a visited neighbor alone is not sufficient.

## Active-recall questions

- [ ] Why pass the parent to DFS?
- [ ] Why must every component be checked?
- [ ] How does the directed-graph version differ?

## Related notes

- [Detect Cycle in an Undirected Graph (BFS)](../00-foundations/detect-cycle-in-an-undirected-graph-bfs.md)
- [Detect Cycle in a Directed Graph](../02-directed-graphs-and-topological-sort/detect-cycle-in-a-directed-graph.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
