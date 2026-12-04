# Children sum property

> **Study card** · Properties & Dfs

- **Pattern:** DFS | Tree mutation
- **Core idea:** The source routine adjusts child values when needed, then recomputes each parent from its children.
- **Watch for:** This is an in-place mutation; confirm the intended property and whether values may be changed before using it.

### Active recall

1. What is changed when parent value exceeds the child sum?
2. When is the parent recomputed?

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

# Children sum property

> Converted from the original standalone C++ source. The implementation is preserved verbatim.

## Complexity

The original source does not document complexity. Add an analysis after reviewing the algorithm.

## C++ solution

```cpp
template <typename T>
struct BinaryTreeNode {
    T data;
    BinaryTreeNode* left;
    BinaryTreeNode* right;
    explicit BinaryTreeNode(T value) : data(value), left(nullptr), right(nullptr) {}
};

void changeTree(BinaryTreeNode<int> *root) {

    // Base Cases.

    if (root == nullptr) {

        return;

    }

    if (root->left == nullptr && root->right == nullptr) {

        return;

    }

    // Calculate the difference between the root and its children.

    int difference = root->data - ((root->left ? root->left->data : 0) + (root->right ? root->right->data : 0));

    /*

        if the difference is positive, increment either

        left or right child node.

    */

    if (difference > 0) {

        if (root->left) {

            root->left->data += difference;

        }

        else {

            root->right->data += difference;

        }

    }

    // Call this function again for the left and right subtree.

    changeTree(root->left);

    changeTree(root->right);

    // Update root with the sum of the left and right child's data.

    root->data =  ((root->left ? root->left->data : 0) + (root->right ? root->right->data : 0));

}
```

## Review notes

- The original source text is preserved in the code block.
- Check judge-provided headers, node definitions, and function signatures before standalone compilation.
- Add the problem statement, intuition, dry run, and test cases after confirming the original problem requirements.
