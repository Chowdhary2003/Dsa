# Adjacency List

> **Pattern:** Representation · directed/undirected · weighted/unweighted  
> **Section:** [Foundations & Graph Representation](../00-foundations/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Store the neighbors of vertex `u` in `adj[u]`. Add `u → v` once for a directed edge and add both directions for an undirected edge. Weighted graphs commonly store `(neighbor, weight)` pairs.

## Complexity

```text
Time: O(V + E) to print all adjacency entries.
Auxiliary space: O(1), excluding the input graph.
```

## C++ implementation

```cpp
void printAdjacencyList(const vector<vector<int>>& graph) {
    int n = graph.size();

    // Iterate over each vertex in the graph
    for (int i = 0; i < n; i++) {
        cout << "Node " << i << ": ";

        // Iterate over the neighbors of the current vertex
        for (const int& neighbor : graph[i]) {
            cout << neighbor << ' ';
        }

        // Move to the next line for the next vertex
        cout << '\n';
    }
}
```

## Pitfalls and edge cases

- State clearly whether the graph is directed, weighted, and 0- or 1-indexed. An adjacency list uses O(V + E) space; a matrix uses O(V²).

## Active-recall questions

- [ ] When do you add one adjacency entry versus two?
- [ ] What is the memory cost for a sparse graph?
- [ ] How would you represent a weighted edge?

## Related notes

- [BFS Traversal](../00-foundations/bfs-traversal.md)
- [DFS Traversal](../00-foundations/dfs-traversal.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
