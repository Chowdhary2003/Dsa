# M-Coloring a Graph

> **Pattern:** Backtracking · constraint satisfaction  
> **Section:** [Backtracking & Tree-Related Notes](../06-backtracking-and-tree-related/README.md)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Assign one of M colors to each vertex so adjacent vertices never share a color. Try a color, check constraints against already colored neighbors, and backtrack on conflict.

## Complexity

```text
Worst-case time: O(M^V × V) for this adjacency-matrix implementation, since each color check scans a row.
Auxiliary space: O(V) for the color array and recursion depth.
```

## C++ implementation

```cpp
/*
        Time Complexity - O(M ^ V)
        Space Complexity - O(V)

        where V is the number of vertices in the graph
        and M is the maximum number of colors allowed
*/

bool isCorrect(vector<vector<int>> &mat, int cur, vector<int> &color, int col)
{
	// Check if there any adjacent node with same color.
	for (int i = 0; i < mat.size(); ++i)
	{
		if (mat[cur][i] && color[i] == col)
		{
			return false;
		}
	}

	return true;
}

bool graphCol(vector<vector<int>> &mat, int m, int cur, vector<int> &color)
{
	if (cur == mat.size())
	{
		return true;
	}

	// Try to color from 1 to 'm'.
	for (int j = 1; j <= m; ++j)
	{
		if (isCorrect(mat, cur, color, j))
		{
			// Color current vertex with 'j' and try to color
			// rest of the graph.
			color[cur] = j;
			if (graphCol(mat, m, cur + 1, color))
			{
				return true;
			}

			// Return the color from the vertex.
			color[cur] = 0;
		}
	}

	return false;
}

string graphColoring(vector<vector<int>> &mat, int m)
{
	int v = mat.size();

	// An array to maintain the color of any mode.
	vector<int> color(v, 0);

	// If graph can be colored using atmost 'm' color,
	// return true, else return false.
	if (graphCol(mat, m, 0, color))
	{
		return "YES";
	}
	else
	{
		return "NO";
	}
}
```

## Pitfalls and edge cases

- The problem is exponential in the worst case. Check only adjacent vertices, and ensure every vertex receives a color before returning success.

## Active-recall questions

- [ ] What constraint must each edge satisfy?
- [ ] What causes backtracking?
- [ ] Why is this not a greedy coloring guarantee?

## Related notes

- [Detect Cycle in an Undirected Graph (DFS)](../00-foundations/detect-cycle-in-an-undirected-graph-dfs.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
