# Invert Binary Tree

> **Study card** · Construction & Transformation

- **Pattern:** Pointer transformation | Mirror
- **Core idea:** Recursively invert both subtrees and exchange the left and right child pointers.
- **Watch for:** This inverts the entire tree; distinguish it from the separate `Mirror` note, whose source code is target/leaf-specific.

### Active recall

1. When are child pointers swapped?
2. Does swapping before or after recursive calls change correctness?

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
Given the root of a binary tree, invert the tree, and return its root.
```



***Complexity:***
```
       Time Complexity: O(N)
       Space Complexity: O(H), Worst case O(N) (skewed tree), best case O(log N) (balanced).
```



***Code:***
```cpp
struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
};

class Solution {
public:
    TreeNode* invertTree(TreeNode* root) {
        // Base case: if node is null, nothing to invert
        if (!root) return nullptr;
        
        // Recursively invert the left and right subtrees
        TreeNode* leftInverted = invertTree(root->left);
        TreeNode* rightInverted = invertTree(root->right);
        
        // Swap left and right children
        root->left = rightInverted;
        root->right = leftInverted;

        return root;
    }
};
```


***Testcases:***

<img width="780" height="1031" alt="Screenshot 2025-07-12 105842" src="https://github.com/user-attachments/assets/739b4791-0e52-4f49-80ee-a8aded284731" />
