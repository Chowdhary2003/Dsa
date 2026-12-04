# Construct Binary Tree from Preorder and Inorder Traversal

> **Study card** · Construction & Transformation

- **Pattern:** Divide and conquer | Tree construction
- **Core idea:** Preorder identifies the root first; inorder splits the left and right subtree ranges.
- **Watch for:** The map-based implementation assumes unique values and matching traversal arrays.

### Active recall

1. Where is the root in preorder?
2. How does the inorder root index determine subtree sizes?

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

***Problem:***
```
Given two integer arrays preorder and inorder where preorder is the preorder traversal of a binary tree and inorder is the inorder traversal of the same tree, construct and return the binary tree.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(n)
```



***Code:***
```cpp
#include <vector>
#include <unordered_map>
#include <memory>  // For smart pointers, optional here

struct TreeNode {
    int val;
    TreeNode *left;
    TreeNode *right;
    TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

class Solution {
    std::unordered_map<int, int> inorderIndexMap;

    TreeNode* buildTreeRecursive(const std::vector<int>& preorder, int preStart, int preEnd,
                                 const std::vector<int>& inorder, int inStart, int inEnd) {
        if (preStart > preEnd || inStart > inEnd) return nullptr;

        int rootVal = preorder[preStart];
        TreeNode* root = new TreeNode(rootVal);

        int rootIndexInorder = inorderIndexMap[rootVal];
        int leftTreeSize = rootIndexInorder - inStart;

        // Recursively build left subtree
        root->left = buildTreeRecursive(preorder, preStart + 1, preStart + leftTreeSize,
                                        inorder, inStart, rootIndexInorder - 1);

        // Recursively build right subtree
        root->right = buildTreeRecursive(preorder, preStart + leftTreeSize + 1, preEnd,
                                         inorder, rootIndexInorder + 1, inEnd);

        return root;
    }

public:
    TreeNode* buildTree(const std::vector<int>& preorder, const std::vector<int>& inorder) {
        inorderIndexMap.clear();
        for (int i = 0; i < (int)inorder.size(); ++i) {
            inorderIndexMap[inorder[i]] = i;
        }
        return buildTreeRecursive(preorder, 0, (int)preorder.size() - 1,
                                  inorder, 0, (int)inorder.size() - 1);
    }
};
```


***Testcases:***

<img src="https://github.com/user-attachments/assets/65911c06-0d62-49a7-a934-c2f9d313bfe0" width="500" />




![Screenshot 2024-11-17 165319](https://github.com/user-attachments/assets/3fcc64fd-2ad8-4291-ba95-ba7e1187e58f)

