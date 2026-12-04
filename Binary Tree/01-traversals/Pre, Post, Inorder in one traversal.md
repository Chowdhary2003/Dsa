# Pre, Post, Inorder in one traversal

> **Study card** · Traversals

- **Pattern:** Traversal | Multi-event DFS
- **Core idea:** A node emits preorder on entry, inorder between subtrees, and postorder on exit.
- **Watch for:** The single-pass version uses explicit traversal states/frames; the source also contains a three-traversal version.

### Active recall

1. At what moment is each traversal value appended?
2. What is the difference between one DFS pass and three DFS passes?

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
Given a binary tree with root node. Return the In-order,Pre-order and Post-order traversal of the binary tree.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(h)
```

1️⃣ Three Separate Traversals

***Code:***
```cpp
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

using namespace std;

class Solution {
public:
    vector<vector<int>> treeTraversal(TreeNode* root) {
        vector<int> inorderRes, preorderRes, postorderRes;

        inorder(root, inorderRes);
        preorder(root, preorderRes);
        postorder(root, postorderRes);

        return {inorderRes, preorderRes, postorderRes};
    }

private:
    void inorder(TreeNode* node, vector<int>& res) {
        if (!node) return;
        inorder(node->left, res);
        res.push_back(node->val);
        inorder(node->right, res);
    }

    void preorder(TreeNode* node, vector<int>& res) {
        if (!node) return;
        res.push_back(node->val);
        preorder(node->left, res);
        preorder(node->right, res);
    }

    void postorder(TreeNode* node, vector<int>& res) {
        if (!node) return;
        postorder(node->left, res);
        postorder(node->right, res);
        res.push_back(node->val);
    }
};
```





2️⃣ Single-Pass DFS

***Code:***
```cpp
#include <vector>

struct TreeNode {
    int val;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
};

using namespace std;

class Solution {
public:
    vector<vector<int>> treeTraversal(TreeNode* root) {
        vector<vector<int>> res(3); // res[0]=inorder, res[1]=preorder, res[2]=postorder
        dfs(root, res);
        return res;
    }

private:
    void dfs(TreeNode* node, vector<vector<int>>& res) {
        if (!node) return;
        res[1].push_back(node->val); // preorder
        dfs(node->left, res);
        res[0].push_back(node->val); // inorder
        dfs(node->right, res);
        res[2].push_back(node->val); // postorder
    }
};
```


***Testcases:***

<img width="486" height="767" alt="Screenshot 2025-11-17 074517" src="https://github.com/user-attachments/assets/ca2eb6cb-16d9-4ba3-8d09-4814e0307f10" />

