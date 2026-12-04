# Balanced Binary Tree

> **Study card** · Properties & Dfs

- **Pattern:** DFS | Early-exit postorder
- **Core idea:** Compute subtree heights bottom-up and report imbalance as soon as a child or current node is unbalanced.
- **Watch for:** The original code calls an undefined helper; the curated code below fixes the helper mismatch and missing headers.

### Active recall

1. What condition makes a node height-balanced?
2. Why is a sentinel/optional result useful for early exit?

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

The source version's `isBalanced` called `checkHeight`, which was not defined, and it used `std::optional` without including `<optional>`. The migrated code block now calls `checkBalanced` consistently and includes the required headers. The exact original file remains in `archive/source-original.zip`.


***Problem:***
```
Given a binary tree, determine if it is height-balanced.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(h), Best: O(log n) for balanced, Worst: O(n) for skewed
```



***Code:***
```cpp
#include <algorithm>
#include <optional>
#include <cstdlib>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

// Returns the subtree height, or std::nullopt when it is unbalanced.
std::optional<int> checkBalanced(TreeNode* node) {
    if (!node) return 0;

    const auto leftHeight = checkBalanced(node->left);
    if (!leftHeight) return std::nullopt;

    const auto rightHeight = checkBalanced(node->right);
    if (!rightHeight) return std::nullopt;

    if (std::abs(*leftHeight - *rightHeight) > 1) return std::nullopt;
    return std::max(*leftHeight, *rightHeight) + 1;
}

bool isBalanced(TreeNode* root) {
    return checkBalanced(root).has_value();
}
```


***Testcases:***

<img width="442" height="721" alt="Screenshot 2025-11-18 075419" src="https://github.com/user-attachments/assets/3f3871d0-4242-40f4-8300-44ebecb0987d" />




```
Input: root = []
Output: true
```
