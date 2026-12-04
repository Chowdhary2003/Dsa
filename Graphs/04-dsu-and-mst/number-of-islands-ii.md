# Number of Islands II

> **Pattern:** Dynamic connectivity · DSU · online additions  
> **Section:** [Disjoint Set Union & Spanning Trees](../04-dsu-and-mst/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

When a land cell is added, create a DSU set and union it with each adjacent existing land cell. Decrease the island count for every successful union.

## Complexity

```text
Time: O(m × n + K × α(mn)) when DSU storage is initialized for all cells and K additions are processed.
Auxiliary space: O(m × n) for DSU.
```

## C++ implementation

```cpp
/*
    Time complexity: O(n * m + q)
    Space complexity: O(n * m + q)

    Where 'n' and 'm' are the dimensions of the grid, and 'q' is the number of queries.
*/

struct DSU
{
    vector<int> e;
    DSU(int N)
    {
        e = vector<int>(N, -1);
    }

    int get(int x)
    {
        return e[x] < 0 ? x : e[x] = get(e[x]);
    }

    bool same_set(int a, int b)
    {
        return get(a) == get(b);
    }

    int size(int x)
    {
        return -e[get(x)];
    }

    bool merge(int x, int y)
    {
        x = get(x);
        y = get(y);
        if (x == y)
            return false;
        if (e[x] > e[y])
            swap(x, y);
        e[x] += e[y];
        e[y] = x;
        return true;
    }
};

vector<int> numberOfIslandII(int n, int m, vector<vector<int>>& queries, int q)
{
    DSU d(n * m);

    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, -1, 0, 1};

    vector<vector<int>> grid(n, vector<int>(m, 0));
    vector<int> ans;
    int count = 0;

    for(vector<int>& query : queries)
    {
        int x = query[0], y = query[1];

        // A repeated add operation does not create a new island.
        if (grid[x][y] == 1) {
            ans.push_back(count);
            continue;
        }

        grid[x][y] = 1;
        count++;

        for(int i = 0; i < 4; i++)
        {
            int a = x + dx[i];
            int b = y + dy[i];

            if(a >= 0 && a < n && b >= 0 && b < m && grid[a][b] == 1)
            {
                if(!d.same_set(x * m + y, a * m + b))
                {
                    count--;
                    d.merge(x * m + y, a * m + b);
                }
            }
        }

        ans.push_back(count);
    }

    return ans;
}
```

## Pitfalls and edge cases

- Ignore duplicate additions; they must not create a new component. Flatten 2D coordinates consistently and check boundaries before union.

## Active-recall questions

- [ ] When does the island count increase?
- [ ] When does it decrease?
- [ ] How should duplicate land additions be handled?

## Related notes

- [Number of Islands](../01-bfs-dfs-and-grids/number-of-islands.md)
- [Making a Large Island](../04-dsu-and-mst/making-a-large-island.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
