# Symmetric Tree

> **Study card** · Properties & Dfs

- **Pattern:** DFS | Mirror-pair comparison
- **Core idea:** Compare left subtree of one side with right subtree of the other, and vice versa.
- **Watch for:** This is not ordinary same-tree comparison: the recursive pairs cross sides.

### Active recall

1. Which node pairs must be compared?
2. Why is comparing left-left incorrect?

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

***Problem:***
```
Given the root of a binary tree, check whether it is a mirror of itself (i.e., symmetric around its center).
```



***Complexity:***
```
       Time Complexity: O(N)
       Space Complexity: O(H)
```



***Code:***
```cpp
#include <iostream>
using namespace std;

// Definition for a binary tree node.
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    // Helper function to compare two subtrees for mirror symmetry
    bool isMirror(TreeNode* left, TreeNode* right) {
        // Both nodes are null, they are symmetric
        if (!left && !right) return true;
        // One of the nodes is null, they are not symmetric
        if (!left || !right) return false;
        // The values must be equal, and recursively check left-right and right-left
        return (left->val == right->val) &&
               isMirror(left->left, right->right) &&
               isMirror(left->right, right->left);
    }

    // Main function to check if the tree is symmetric
    bool isSymmetric(TreeNode* root) {
        // A null tree is symmetric
        if (!root) return true;
        // Check if the tree is symmetric around its center
        return isMirror(root->left, root->right);
    }
};
```


***Testcases:***

![Screenshot 2025-05-19 104956](https://github.com/user-attachments/assets/875f6561-5006-472b-b573-85f34d31211c)
