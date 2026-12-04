# Clone Graph

> **Pattern:** Graph traversal · hash map · deep copy  
> **Section:** [BFS, DFS & Grid Traversal](../01-bfs-dfs-and-grids/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given a reference of a node in a connected undirected graph.

Return a deep copy (clone) of the graph.

Each node in the graph contains a value (int) and a list (List[Node]) of its neighbors.

class Node {
    public int val;
    public List<Node> neighbors;
}

## Core idea

Traverse the original graph and keep a map from each original node pointer to its cloned node. Create the clone before exploring neighbors so cycles and self-loops are handled.

## Complexity

```text
Time Complexity: O(N + E)
       Space Complexity: O(N)
```

## C++ implementation

```cpp
// Definition for a Node.
class Node {
public:
    int val;
    std::vector<Node*> neighbors;
    Node() : val(0), neighbors() {}
    Node(int _val) : val(_val), neighbors() {}
    Node(int _val, std::vector<Node*> _neighbors)
        : val(_val), neighbors(_neighbors) {}
};

class Solution {
public:
    // Hash map to keep track of cloned nodes
    std::unordered_map<Node*, Node*> visited;

    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        return dfs(node);
    }

private:
    Node* dfs(Node* node) {
        // If the node was already cloned, return it
        if (visited.find(node) != visited.end()) {
            return visited[node];
        }

        // Create a clone node
        Node* clone = new Node(node->val);
        visited[node] = clone;  // Mark as visited

        // Clone neighbors recursively
        for (Node* neighbor : node->neighbors) {
            clone->neighbors.push_back(dfs(neighbor));
        }

        return clone;
    }
};
```

## Examples and test cases

<img width="1369" height="1387" alt="Screenshot 2025-07-11 083044" src="https://github.com/user-attachments/assets/0a9dd2c4-6f86-49fe-98bd-acb69d9b0acc" />

## Pitfalls and edge cases

- A shallow copy reuses original neighbor pointers. The map must be keyed by node identity, not just by a value that may be duplicated.

## Active-recall questions

- [ ] Why create and store the clone before recursing?
- [ ] How does the map prevent infinite recursion?
- [ ] What is the difference between shallow and deep copy?

## Related notes

- [DFS Traversal](../00-foundations/dfs-traversal.md)
- [BFS Traversal](../00-foundations/bfs-traversal.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
