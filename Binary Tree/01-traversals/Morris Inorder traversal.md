# Morris Inorder traversal

> **Study card** · Traversals

- **Pattern:** Traversal | Morris
- **Core idea:** Use the inorder predecessor’s right pointer as a temporary thread to return without a stack.
- **Watch for:** The algorithm temporarily mutates pointers and must remove every thread before finishing.

### Active recall

1. How is the inorder predecessor found?
2. When is the current node emitted?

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
Given the root of a binary tree, return the inorder traversal of its nodes' values.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(1)
```



***Code:***
```cpp
#include <vector>
using std::vector;

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
};

class Solution {
public:
    vector<int> inorderTraversal(TreeNode* root) {
        vector<int> result;
        TreeNode* curr = root;

        while (curr) {
            if (!curr->left) {
                // No left child → visit node
                result.push_back(curr->val);
                curr = curr->right;
            } else {
                // Find inorder predecessor
                TreeNode* pred = curr->left;
                while (pred->right && pred->right != curr) {
                    pred = pred->right;
                }

                if (!pred->right) {
                    // Thread the tree
                    pred->right = curr;
                    curr = curr->left;
                } else {
                    // Left subtree done → visit node and remove thread
                    pred->right = nullptr;
                    result.push_back(curr->val);
                    curr = curr->right;
                }
            }
        }

        return result;
    }
};
```


***Testcases:***

<img width="276" height="443" alt="Screenshot 2025-11-16 075428" src="https://github.com/user-attachments/assets/400a837a-6485-49f8-99b3-d62593bea2ff" />


<img width="514" height="463" alt="Screenshot 2025-11-16 075438" src="https://github.com/user-attachments/assets/9c413288-6241-4ff9-b5b2-c70d3b885949" />
