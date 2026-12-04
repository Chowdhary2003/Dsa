# Root-to-Leaf Paths in Binary Tree

> **Study card** · Properties & Dfs

- **Pattern:** DFS | Path backtracking
- **Core idea:** The implementation collects every root-to-leaf path and formats values with arrows.
- **Watch for:** The original filename says root-to-node, but the stated task and code return root-to-leaf paths; the upgraded filename reflects the implementation.

### Active recall

1. What is the leaf condition?
2. How would you change the method to return one path to a target node?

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

### Naming clarification

The source problem text and `binaryTreePaths` implementation return all root-to-leaf paths. The original filename suggested a single root-to-target-node path, so this migrated file is renamed to match the implemented task.

***Problem:***
```
Given the root of a binary tree. Return all the root-to-leaf paths in the binary tree.


A leaf node of a binary tree is the node which does not have a left and right child.
```



***Complexity:***
```
       Time Complexity: O(N), O(N * H) in the worst case
       Space Complexity: O(H), O(N * H) in the worst case
```



***Code:***
```cpp
#include <vector>
#include <string>
#include <sstream>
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
    vector<string> binaryTreePaths(TreeNode* root) {
        vector<string> result;
        if (!root) return result; // empty tree edge case
        string path;
        dfs(root, path, result);
        return result;
    }

private:
    void dfs(TreeNode* node, string path, vector<string>& result) {
        if (!node) return;

        // Append current node's value to path
        if (!path.empty()) path += "->";
        path += to_string(node->val);

        // Leaf node: add path to result
        if (!node->left && !node->right) {
            result.push_back(path);
            return;
        }

        // Recurse on children
        dfs(node->left, path, result);
        dfs(node->right, path, result);
    }
};
```


***Testcases:***

<img width="471" height="407" alt="Screenshot 2025-11-17 072920" src="https://github.com/user-attachments/assets/fd29a744-609a-4337-9dd9-c796a837fe12" />




<img width="505" height="745" alt="Screenshot 2025-11-17 072928" src="https://github.com/user-attachments/assets/f413cf46-1acb-4028-a46e-effeea625e0b" />

