# Mirror

> **Study card** · Construction & Transformation

- **Pattern:** Pointer transformation | Needs source clarification
- **Core idea:** The preserved function accepts both a root and a leaf value and appears to transform nodes along a selected path.
- **Watch for:** The source archive contains no problem statement and this is not the standard whole-tree inversion routine; verify the intended contract before relying on it.

### Active recall

1. What does the `leaf` argument identify?
2. Which nodes are actually modified by the implementation?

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

### Review status

The source archive did not contain a problem statement for this function. Its `leaf` parameter and return behavior are not explained in the source, so treat this as an unverified platform-specific variant rather than a general mirror/invert solution.

# Mirror

> Converted from the original standalone C++ source. The implementation is preserved verbatim.

## Complexity

The original source does not document complexity. Add an analysis after reviewing the algorithm.

## C++ solution

```cpp
#include <utility>
using std::swap;

template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(T value) : data(value), left(nullptr), right(nullptr) {}
};

TreeNode<int>* invertBinaryTree(TreeNode<int>* root, TreeNode<int>* leaf) {
    // If the root is nullptr, return nullptr
    if (root == nullptr) {
        return nullptr;
    }

    // If the current node is the leaf node, swap its left and right children
    if (root->data == leaf->data) {
        swap(root->left, root->right);
        return root;
    }

    // Recursively invert the left and right subtrees
    TreeNode<int>* left = invertBinaryTree(root->left, leaf);
    TreeNode<int>* right = invertBinaryTree(root->right, leaf);

    // If the left subtree is not nullptr, swap its left and right children and attach it to the current node's left
    if (left != nullptr) {
        swap(left->left, left->right);
        root->left = left;
    }
    
    // If the right subtree is not nullptr, swap its left and right children and attach it to the current node's right
    if (right != nullptr) {
        swap(right->left, right->right);
        root->right = right;
    }

    // Return the root of the inverted binary tree
    return (left != nullptr) ? left : right;
}
```

## Review notes

- The original source text is preserved in the code block.
- Check judge-provided headers, node definitions, and function signatures before standalone compilation.
- Add the problem statement, intuition, dry run, and test cases after confirming the original problem requirements.
