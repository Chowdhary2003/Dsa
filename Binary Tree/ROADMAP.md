# Learning Roadmap

Follow the groups in order, but do not rush to advanced problems until you can explain the earlier pattern without memorizing code.

## Stage 0 — Tree model and recursion

Know the node representation (`value`, `left`, `right`), null pointers, root/leaf/internal nodes, height, depth, and the difference between a node count and an edge count. Practise tracing a recursive call stack.

**Checkpoint:** explain the base case and return value of a recursive tree function.

## Stage 1 — DFS traversal patterns

1. [Preorder](01-traversals/Binary%20Tree%20Preorder%20Traversal.md)
2. [Inorder](01-traversals/Binary%20Tree%20Inorder%20Traversal.md)
3. [Postorder](01-traversals/Binary%20Tree%20Postorder%20Traversal.md)
4. [All three traversals](01-traversals/Pre,%20Post,%20Inorder%20in%20one%20traversal.md)
5. [Morris inorder](01-traversals/Morris%20Inorder%20traversal.md) and [Morris preorder](01-traversals/Morris%20preorder%20traversal.md)

**Checkpoint:** reproduce each traversal recursively and iteratively, and explain when postorder is useful for child-to-parent information.

## Stage 2 — BFS, levels, and views

Start with [level order](02-level-order-and-views/Binary%20Tree%20Level%20Order%20Traversal.md), then [zigzag](02-level-order-and-views/Zigzag%20Traversal.md), [left view](02-level-order-and-views/Left%20View%20of%20Binary%20Tree.md), and [right view](02-level-order-and-views/Binary%20Tree%20Right%20Side%20View.md). Continue with [top](02-level-order-and-views/Top%20View%20of%20Binary%20Tree.md), [bottom](02-level-order-and-views/Bottom%20View%20of%20Binary%20Tree.md), [vertical](02-level-order-and-views/Vertical%20Order%20Traversal%20of%20a%20Binary%20Tree.md), [diagonal](02-level-order-and-views/Diagonal%20Tree%20Traversal.md), and [boundary traversal](02-level-order-and-views/Tree%20Boundary%20Traversal.md). Finish with [maximum width](02-level-order-and-views/Maximum%20Width%20of%20Binary%20Tree.md).

**Checkpoint:** draw horizontal distances and level boundaries by hand before writing code.

## Stage 3 — Properties and postorder reasoning

Study [height](03-properties-and-dfs/Height.md), [maximum depth](03-properties-and-dfs/Maximum%20Depth%20of%20Binary%20Tree.md), [balance](03-properties-and-dfs/Balanced%20Binary%20Tree.md), [diameter](03-properties-and-dfs/Diameter%20of%20Binary%20Tree.md), and [maximum path sum](03-properties-and-dfs/Binary%20Tree%20Maximum%20Path%20Sum.md). Then compare trees with [same tree](03-properties-and-dfs/Same%20Tree.md) and [symmetric tree](03-properties-and-dfs/Symmetric%20Tree.md). Finish with [children sum property](03-properties-and-dfs/Children%20sum%20property.md) and [root-to-leaf paths](03-properties-and-dfs/Root-to-Leaf%20Paths%20in%20Binary%20Tree.md).

**Checkpoint:** for each DFS, state exactly what the recursive function returns to its parent and what global information it updates.

## Stage 4 — Construction and pointer transformations

Construct from [preorder + inorder](04-construction-and-transformation/Construct%20Binary%20Tree%20from%20Preorder%20and%20Inorder%20Traversal.md) and [inorder + postorder](04-construction-and-transformation/Construct%20Binary%20Tree%20from%20Inorder%20and%20Postorder%20Traversal.md). Compare the [platform template variant](04-construction-and-transformation/Inorder-Postorder%20Construction%20%28Template%20Variant%29.md). Then practise [flattening](04-construction-and-transformation/Flatten%20Binary%20Tree%20to%20Linked%20List.md), [CDLL conversion](04-construction-and-transformation/Binary%20Tree%20to%20CDLL.md), [serialization](04-construction-and-transformation/Serialize%20and%20Deserialize%20Binary%20Tree.md), [next pointers](04-construction-and-transformation/Populating%20Next%20Right%20Pointers%20in%20Each%20Node.md), and [inversion](04-construction-and-transformation/Invert%20Binary%20Tree.md). Treat [Mirror](04-construction-and-transformation/Mirror.md) as review-needed until its original contract is recovered.

**Checkpoint:** identify which pointers change, whether the transformation is in-place, and whether the original tree can be restored.

## Stage 5 — Advanced patterns

Study [LCA of two nodes](05-advanced-patterns/Lowest%20Common%20Ancestor%20of%20a%20Binary%20Tree.md), [LCA of three nodes](05-advanced-patterns/LCA%20of%203%20nodes.md), [distance K](05-advanced-patterns/All%20Nodes%20Distance%20K%20in%20Binary%20Tree.md), [complete-tree node counting](05-advanced-patterns/Count%20Complete%20Tree%20Nodes.md), and [binary tree cameras](05-advanced-patterns/Binary%20Tree%20Cameras.md).

**Checkpoint:** explain why each problem needs its specific invariant: ancestor propagation, parent mapping, complete-level indexing, or greedy subtree states.

## Completion standard

A problem is complete only when you can solve it from a blank editor, state its complexity, explain its assumptions, and pass at least one edge-case test without looking at the stored code.
