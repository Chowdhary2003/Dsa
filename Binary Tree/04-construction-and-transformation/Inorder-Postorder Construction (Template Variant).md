# Inorder-Postorder Construction (Template Variant)

> **Study card** · Construction & Transformation

- **Pattern:** Divide and conquer | Platform template
- **Core idea:** This is a second inorder/postorder construction variant using a templated platform node type.
- **Watch for:** It duplicates the neighboring construction problem concept but uses a different judge signature; value uniqueness is assumed.

### Active recall

1. How does this template version differ from the standalone TreeNode version?
2. Why is postorder consumed from right to left?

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

### Input assumptions

The map-based implementations assume the traversal arrays have equal lengths, describe the same tree, and contain unique values. Duplicate values make a single value-to-index map ambiguous.

# Construct binary tree

> Converted from the original standalone C++ source. The implementation is preserved verbatim.

## Complexity

The original source does not document complexity. Add an analysis after reviewing the algorithm.

## C++ solution

```cpp
#include <vector>
#include <unordered_map>
using namespace std;

template <typename T>
struct TreeNode {
    T data;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(T value) : data(value), left(nullptr), right(nullptr) {}
};

TreeNode<int>* buildTreeHelper(vector<int>& inorder, int inStart, int inEnd, vector<int>& postorder, int& postIndex, unordered_map<int, int>& inorderMap) {

    if (inStart > inEnd) {

        return nullptr;

    }

    

    int rootValue = postorder[postIndex];

    TreeNode<int>* root = new TreeNode<int>(rootValue);

    postIndex--;

    

    int inorderIndex = inorderMap[rootValue];

    

    // Recursively build the right subtree

    root->right = buildTreeHelper(inorder, inorderIndex + 1, inEnd, postorder, postIndex, inorderMap);

    

    // Recursively build the left subtree

    root->left = buildTreeHelper(inorder, inStart, inorderIndex - 1, postorder, postIndex, inorderMap);

    

    return root;

}

TreeNode<int>* buildTree(vector<int>& inorder, vector<int>& postorder) {

    int n = inorder.size();

    int postIndex = n - 1;

    

    // Create a HashMap to store the indices of inorder values

    unordered_map<int, int> inorderMap;

    for (int i = 0; i < n; i++) {

        inorderMap[inorder[i]] = i;

    }

    

    // Construct the binary tree using the helper function

    return buildTreeHelper(inorder, 0, n - 1, postorder, postIndex, inorderMap);

}

```

## Review notes

- The original source text is preserved in the code block.
- Check judge-provided headers, node definitions, and function signatures before standalone compilation.
- Add the problem statement, intuition, dry run, and test cases after confirming the original problem requirements.
