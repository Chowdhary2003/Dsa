# Binary Tree — All Problems

**39 problems · 5 topics · one overview.**

This page is the complete problem catalogue for the repository. Every problem links directly to its Markdown solution. Use your browser’s find (`Ctrl+F` / `⌘F`) to jump to a problem, pattern, or idea.

## Topics

| Topic | Problems | Jump to section |
|---|---:|---|
| Traversals | 6 | [Open](#traversals) |
| Level Order And Views | 10 | [Open](#level-order-and-views) |
| Properties And DFS | 9 | [Open](#properties-and-dfs) |
| Construction And Transformation | 9 | [Open](#construction-and-transformation) |
| Advanced Patterns | 5 | [Open](#advanced-patterns) |

---

## Traversals

| Problem | Pattern | Core idea |
|---|---|---|
| [Binary Tree Preorder Traversal](./01-traversals/Binary%20Tree%20Preorder%20Traversal.md) | Traversal | DFS | Visit node, then left subtree, then right subtree (root-left-right). |
| [Binary Tree Inorder Traversal](./01-traversals/Binary%20Tree%20Inorder%20Traversal.md) | Traversal | DFS | Visit the left subtree, node, then right subtree (left-root-right). |
| [Binary Tree Postorder Traversal](./01-traversals/Binary%20Tree%20Postorder%20Traversal.md) | Traversal | DFS | Visit left subtree, right subtree, then the node (left-right-root). |
| [Pre, Post, Inorder in one traversal](./01-traversals/Pre,%20Post,%20Inorder%20in%20one%20traversal.md) | Traversal | Multi-event DFS | A node emits preorder on entry, inorder between subtrees, and postorder on exit. |
| [Morris Inorder traversal](./01-traversals/Morris%20Inorder%20traversal.md) | Traversal | Morris | Use the inorder predecessor’s right pointer as a temporary thread to return without a stack. |
| [Morris preorder traversal](./01-traversals/Morris%20preorder%20traversal.md) | Traversal | Morris | Thread the inorder predecessor to the current node and emit the current node when first encountered. |

## Level Order And Views

| Problem | Pattern | Core idea |
|---|---|---|
| [Binary Tree Level Order Traversal](./02-level-order-and-views/Binary%20Tree%20Level%20Order%20Traversal.md) | BFS | Level order | Use a queue and process exactly the number of nodes present at the start of each level. |
| [Zigzag Traversal](./02-level-order-and-views/Zigzag%20Traversal.md) | BFS | Level order | Process nodes level by level and alternate the output direction on every level. |
| [Left View of Binary Tree](./02-level-order-and-views/Left%20View%20of%20Binary%20Tree.md) | BFS / DFS | View | Keep the first node encountered at each depth when traversing left before right. |
| [Binary Tree Right Side View](./02-level-order-and-views/Binary%20Tree%20Right%20Side%20View.md) | BFS | View | Keep the last node encountered at each level in left-to-right BFS. |
| [Top View of Binary Tree](./02-level-order-and-views/Top%20View%20of%20Binary%20Tree.md) | BFS + horizontal distance | Track the first node encountered at each horizontal distance, then output columns from left to right. |
| [Bottom View of Binary Tree](./02-level-order-and-views/Bottom%20View%20of%20Binary%20Tree.md) | BFS + horizontal distance | Track the latest level-order node at each horizontal distance, then emit sorted columns. |
| [Vertical Order Traversal of a Binary Tree](./02-level-order-and-views/Vertical%20Order%20Traversal%20of%20a%20Binary%20Tree.md) | BFS + coordinate ordering | Group nodes by column and order each column by row, then by value for equal row and column. |
| [Diagonal Tree Traversal](./02-level-order-and-views/Diagonal%20Tree%20Traversal.md) | BFS / diagonal grouping | Nodes reached by moving right stay on the same diagonal; moving left advances to the next diagonal. |
| [Tree Boundary Traversal](./02-level-order-and-views/Tree%20Boundary%20Traversal.md) | Boundary decomposition | Append root, non-leaf left boundary, all leaves, then non-leaf right boundary in reverse. |
| [Maximum Width of Binary Tree](./02-level-order-and-views/Maximum%20Width%20of%20Binary%20Tree.md) | BFS + positional indexing | Assign complete-tree-style indices to nodes and compute the gap between first and last indices per level. |

## Properties And Dfs

| Problem | Pattern | Core idea |
|---|---|---|
| [Height](./03-properties-and-dfs/Height.md) | DFS | Tree property | The height is one plus the larger child-subtree height; the source uses zero for an empty subtree. |
| [Maximum Depth of Binary Tree](./03-properties-and-dfs/Maximum%20Depth%20of%20Binary%20Tree.md) | DFS | Tree property | Return zero for an empty subtree and one plus the larger child depth. |
| [Balanced Binary Tree](./03-properties-and-dfs/Balanced%20Binary%20Tree.md) | DFS | Early-exit postorder | Compute subtree heights bottom-up and report imbalance as soon as a child or current node is unbalanced. |
| [Diameter of Binary Tree](./03-properties-and-dfs/Diameter%20of%20Binary%20Tree.md) | DFS | Postorder aggregation | At each node, combine left and right subtree heights to update the best path through that node. |
| [Binary Tree Maximum Path Sum](./03-properties-and-dfs/Binary%20Tree%20Maximum%20Path%20Sum.md) | DFS | Gain + global optimum | Return the best one-sided gain to the parent while updating a global best path that may use both children. |
| [Same Tree](./03-properties-and-dfs/Same%20Tree.md) | DFS | Structural comparison | Two trees match only when corresponding nodes are both null or both exist with equal values and matching children. |
| [Symmetric Tree](./03-properties-and-dfs/Symmetric%20Tree.md) | DFS | Mirror-pair comparison | Compare left subtree of one side with right subtree of the other, and vice versa. |
| [Children sum property](./03-properties-and-dfs/Children%20sum%20property.md) | DFS | Tree mutation | The source routine adjusts child values when needed, then recomputes each parent from its children. |
| [Root-to-Leaf Paths in Binary Tree](./03-properties-and-dfs/Root-to-Leaf%20Paths%20in%20Binary%20Tree.md) | DFS | Path backtracking | The implementation collects every root-to-leaf path and formats values with arrows. |

## Construction And Transformation

| Problem | Pattern | Core idea |
|---|---|---|
| [Construct Binary Tree from Preorder and Inorder Traversal](./04-construction-and-transformation/Construct%20Binary%20Tree%20from%20Preorder%20and%20Inorder%20Traversal.md) | Divide and conquer | Tree construction | Preorder identifies the root first; inorder splits the left and right subtree ranges. |
| [Construct Binary Tree from Inorder and Postorder Traversal](./04-construction-and-transformation/Construct%20Binary%20Tree%20from%20Inorder%20and%20Postorder%20Traversal.md) | Divide and conquer | Tree construction | Postorder identifies the root last; inorder splits the left and right subtree ranges. |
| [Inorder-Postorder Construction (Template Variant)](./04-construction-and-transformation/Inorder-Postorder%20Construction%20%28Template%20Variant%29.md) | Divide and conquer | Platform template | This is a second inorder/postorder construction variant using a templated platform node type. |
| [Flatten Binary Tree to Linked List](./04-construction-and-transformation/Flatten%20Binary%20Tree%20to%20Linked%20List.md) | Pointer rewiring | Preorder | Splice the left subtree into the right pointer chain, then attach the original right subtree after the left subtree’s rightmost node. |
| [Binary Tree to CDLL](./04-construction-and-transformation/Binary%20Tree%20to%20CDLL.md) | Pointer rewiring | Inorder + circular list | Convert subtrees into circular doubly linked lists and concatenate left list, root, and right list. |
| [Serialize and Deserialize Binary Tree](./04-construction-and-transformation/Serialize%20and%20Deserialize%20Binary%20Tree.md) | Representation | Serialization | Encode enough node and null information to reconstruct both values and exact tree shape. |
| [Populating Next Right Pointers in Each Node](./04-construction-and-transformation/Populating%20Next%20Right%20Pointers%20in%20Each%20Node.md) | Level linking | Perfect tree | Use the already-built next chain on one level to connect children on the next level. |
| [Invert Binary Tree](./04-construction-and-transformation/Invert%20Binary%20Tree.md) | Pointer transformation | Mirror | Recursively invert both subtrees and exchange the left and right child pointers. |
| [Mirror](./04-construction-and-transformation/Mirror.md) | Pointer transformation | Needs source clarification | The preserved function accepts both a root and a leaf value and appears to transform nodes along a selected path. |

## Advanced Patterns

| Problem | Pattern | Core idea |
|---|---|---|
| [All Nodes Distance K in Binary Tree](./05-advanced-patterns/All%20Nodes%20Distance%20K%20in%20Binary%20Tree.md) | Graph view of a tree | BFS | Build parent links, then run BFS from the target through left, right, and parent neighbors. |
| [Lowest Common Ancestor of a Binary Tree](./05-advanced-patterns/Lowest%20Common%20Ancestor%20of%20a%20Binary%20Tree.md) | DFS | Lowest common ancestor | Return a found target upward; the first node receiving non-null results from both sides is the LCA. |
| [LCA of 3 nodes](./05-advanced-patterns/LCA%20of%203%20nodes.md) | DFS | Multi-target LCA | Propagate a candidate upward and return the first node whose subtrees contain target values. |
| [Count Complete Tree Nodes](./05-advanced-patterns/Count%20Complete%20Tree%20Nodes.md) | Complete-tree property | Binary search | Use the complete-tree shape to count all full levels and binary-search the last level for existing positions. |
| [Binary Tree Cameras](./05-advanced-patterns/Binary%20Tree%20Cameras.md) | DFS | Greedy three-state postorder | Classify each subtree as camera-present, covered, or needs a camera; place cameras only when a child needs coverage. |

## Pattern lookup

| Pattern | Start with |
|---|---|
| Recursive traversal order | [Binary Tree Preorder Traversal](./01-traversals/Binary%20Tree%20Preorder%20Traversal.md) |
| Iterative traversal | [Binary Tree Inorder Traversal](./01-traversals/Binary%20Tree%20Inorder%20Traversal.md) |
| Morris traversal / O(1) auxiliary space | [Morris Inorder traversal](./01-traversals/Morris%20Inorder%20traversal.md) |
| Breadth-first search | [Binary Tree Level Order Traversal](./02-level-order-and-views/Binary%20Tree%20Level%20Order%20Traversal.md) |
| Tree views / horizontal distance | [Top View of Binary Tree](./02-level-order-and-views/Top%20View%20of%20Binary%20Tree.md) |
| Postorder aggregation | [Diameter of Binary Tree](./03-properties-and-dfs/Diameter%20of%20Binary%20Tree.md) |
| Path contribution / global answer | [Binary Tree Maximum Path Sum](./03-properties-and-dfs/Binary%20Tree%20Maximum%20Path%20Sum.md) |
| Tree construction from traversals | [Construct Binary Tree from Preorder and Inorder Traversal](./04-construction-and-transformation/Construct%20Binary%20Tree%20from%20Preorder%20and%20Inorder%20Traversal.md) |
| Pointer rewiring | [Flatten Binary Tree to Linked List](./04-construction-and-transformation/Flatten%20Binary%20Tree%20to%20Linked%20List.md) |
| Parent mapping + BFS | [All Nodes Distance K in Binary Tree](./05-advanced-patterns/All%20Nodes%20Distance%20K%20in%20Binary%20Tree.md) |
| Greedy postorder states | [Binary Tree Cameras](./05-advanced-patterns/Binary%20Tree%20Cameras.md) |
