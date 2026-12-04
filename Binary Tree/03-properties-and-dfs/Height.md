# Height

> **Study card** · Properties & Dfs

- **Pattern:** DFS | Tree property
- **Core idea:** The height is one plus the larger child-subtree height; the source uses zero for an empty subtree.
- **Watch for:** Confirm whether the platform defines height in nodes or edges; this implementation counts nodes.

### Active recall

1. What is the base case for an empty tree?
2. Is this implementation measuring nodes or edges?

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

### Migration correction

The original function used `max` without including `<algorithm>` or qualifying `std::max`. The migrated snippet adds the header and qualification.

# Height

> Converted from the original standalone C++ source. The implementation is preserved verbatim.

## Complexity

The original source does not document complexity. Add an analysis after reviewing the algorithm.

## C++ solution

```cpp
#include <algorithm>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

int getHeight(TreeNode* root) {

    // Base case: if the root is null, the height is 0

    if (root == nullptr)

        return 0;

    // Recursive case: calculate the height of the left and right subtrees

    int leftHeight = getHeight(root->left);

    int rightHeight = getHeight(root->right);

    // Return the maximum height of the left and right subtrees, plus 1 for the current node

    return std::max(leftHeight, rightHeight) + 1;

}

```

## Review notes

- The original source text is preserved in the code block.
- Check judge-provided headers, node definitions, and function signatures before standalone compilation.
- Add the problem statement, intuition, dry run, and test cases after confirming the original problem requirements.
