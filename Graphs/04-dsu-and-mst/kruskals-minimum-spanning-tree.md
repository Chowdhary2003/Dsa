# Kruskal’s Minimum Spanning Tree

> **Pattern:** MST · edge sorting · DSU  
> **Section:** [Disjoint Set Union & Spanning Trees](../04-dsu-and-mst/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Sort edges by weight and add an edge only when its endpoints are in different DSU components. Stop after V−1 accepted edges for a connected graph.

## Complexity

```text
Time: O(E log E) for sorting edges, plus near-linear DSU operations.
Auxiliary space: O(V) for DSU, excluding the input edge list.
```

## C++ implementation

```cpp
/*
    Time Complexity: O(m * log(m) + n)
    Space Complexity: O(n + m)

    Where 'n' and 'm' denotes the number of nodes and edges in the graph, respectively.
*/

struct DSU
{
    vector<int> e;
    DSU(int n)
    {
        e = vector<int>(n, -1);
    }

    int parent(int x)
    {
        return e[x] < 0 ? x : e[x] = parent(e[x]);
    }

    int size(int x)
    {
        return -e[parent(x)];
    }

    bool union_sets(int x, int y)
    {  // union by size
        x = parent(x);
        y = parent(y);
        if (x == y) 
            return false;
        if (e[x] > e[y])
            swap(x, y);
        e[x] += e[y];
        e[y] = x;
        return true;
    }
};

// Custom comparator to sort the edges.
bool compare(vector <int> const &a, vector <int> const &b)
{
    return a[2] < b[2];
}

int kruskalMST(int n, vector<vector<int>> &edges)
{
    DSU d(n + 1);

    // To store the weight of MST.
    int cost = 0;

    // Sort the edges in ascending order by its weight.
    sort(edges.begin(), edges.end(), compare);

    // Start traversign through the edges.
    for (auto& edge: edges)
    {
        // Check if both vertices of current edge belong to different sets(subtrees).
        if (d.parent(edge[0]) != d.parent(edge[1]))
        {
            // Add the weight of the current edge.
            cost += edge[2];

            // Merge the two sets(subtrees).
            d.union_sets(edge[0], edge[1]);
        }
    }
    return cost;
}
```

## Pitfalls and edge cases

- A minimum spanning tree is defined for a connected undirected weighted graph. If disconnected, Kruskal produces a minimum spanning forest. Use path compression and union by rank/size.

## Active-recall questions

- [ ] Why sort edges by weight?
- [ ] How does DSU prevent cycles?
- [ ] How many edges does a tree with V vertices contain?

## Related notes

- [Redundant Connection](../04-dsu-and-mst/redundant-connection.md)
- [Number of Operations to Make Network Connected](../04-dsu-and-mst/number-of-operations-to-make-network-connected.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
