# Delete Operation for Two Strings

> **Pattern family:** String DP and subsequence DP  
> **Reference implementation:** [`delete-operation-for-two-strings.cpp`](../../solutions/04-string-dp/delete-operation-for-two-strings.cpp)  
> **Source preservation:** The uploaded note content is retained below. Where the note had multiple C++ blocks, all versions remain here; the standalone solution file uses the final C++ block as the canonical extract.

## Original note

<!-- Original content from the uploaded archive begins below. -->

***Problem:***
```
Given two strings word1 and word2, return the minimum number of steps required to make word1 and word2 the same.

In one step, you can delete exactly one character in either string.
```



***Complexity:***
```
       Time Complexity: O(m * n)
       Space Complexity: O(m * n)
```



***Code:***
```cpp
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    int minDistance(string word1, string word2) {
        int m = word1.size();
        int n = word2.size();
        
        // dp[i][j] = LCS of word1[0..i-1] and word2[0..j-1]
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, 0));

        for (int i = 1; i <= m; ++i) {
            for (int j = 1; j <= n; ++j) {
                if (word1[i - 1] == word2[j - 1])
                    dp[i][j] = 1 + dp[i - 1][j - 1];
                else
                    dp[i][j] = max(dp[i - 1][j], dp[i][j - 1]);
            }
        }

        int lcs = dp[m][n];
        return (m - lcs) + (n - lcs);
    }
};
```


***Testcases:***
```
Input: word1 = "sea", word2 = "eat"
Output: 2
Explanation: You need one step to make "sea" to "ea" and another step to make "eat" to "ea".
```

```
Input: word1 = "leetcode", word2 = "etco"
Output: 4
```
