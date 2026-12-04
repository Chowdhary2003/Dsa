# LCA of 3 nodes

> **Study card** · Advanced Patterns

- **Pattern:** DFS | Multi-target LCA
- **Core idea:** Propagate a candidate upward and return the first node whose subtrees contain target values.
- **Watch for:** The implementation does not verify that all three target values exist; it relies on the problem constraints.

### Active recall

1. How does a matching root value propagate?
2. What additional state is needed if targets are not guaranteed to exist?

### Revision log

- [ ] First solve — date: `____`
- [ ] Recall after 1 day — date: `____`
- [ ] Recall after 3 days — date: `____`
- [ ] Recall after 7 days — date: `____`
- [ ] Recall after 14 days — date: `____`
- [ ] Recall after 30 days — date: `____`

---

## Original problem note and solution

> The source note is retained below with the corrections and clarifications called out in this study card. The exact uploaded archive is preserved in `archive/source-original.zip`.

### Input assumption

The recursive routine propagates a candidate but does not separately count how many of the three target values were found. Its correctness therefore depends on the source problem guaranteeing all three target nodes are present.

# LCA of 3 nodes

> Converted from the original standalone C++ source. The implementation is preserved verbatim.

## Complexity

- **Time complexity (as documented in source):** `O(N)`
- **Space complexity (as documented in source):** `O(N)`

## C++ solution

```cpp
template <typename T>
struct BinaryTreeNode {
    T data;
    BinaryTreeNode* left;
    BinaryTreeNode* right;
    explicit BinaryTreeNode(T value) : data(value), left(nullptr), right(nullptr) {}
};

/*

    Time Complexity: O(N)
    Space Complexity: O(N)
    
    Where N is the total nodes in binary tree.

*/

BinaryTreeNode<int>* lcaOfThreeNodes(BinaryTreeNode<int>* root, int node1, int node2, int node3) {
    if (root == nullptr) {
        return nullptr;
    }

    // Check if root is any of the three nodes.
    if (root->data == node1 || root->data == node2 || root->data == node3) {
        return root;
    }

    BinaryTreeNode<int>* left = lcaOfThreeNodes(root->left, node1, node2, node3);
    BinaryTreeNode<int>* right = lcaOfThreeNodes(root->right, node1, node2, node3);

    // If both subtree return not-Null value it means current node could be LCA.
    if (left != nullptr && right != nullptr) {
        return root;
    }
    // If left subbtree return not-null value then for now return node is LCA.
    else if (left != nullptr) {

        return left;
    }
    // If right subbtree return not-null value then for now return node is LCA.
    else {
        return right;
    }
}
```

## Review notes

- The original source text is preserved in the code block.
- Check judge-provided headers, node definitions, and function signatures before standalone compilation.
- Add the problem statement, intuition, dry run, and test cases after confirming the original problem requirements.
