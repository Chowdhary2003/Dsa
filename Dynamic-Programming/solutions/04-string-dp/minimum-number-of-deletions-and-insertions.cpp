// Problem: Minimum number of deletions and insertions
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/minimum-number-of-deletions-and-insertions.md.
// This is a judge-style snippet: add a main() or platform wrapper when running locally.

#include <algorithm>
#include <array>
#include <cmath>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

int minOperations(string str1, string str2) { 
    int m = str1.size();  // Length of the first string
    int n = str2.size();  // Length of the second string
    
    int L[m+1][n+1];  // Create a 2D array for dynamic programming
    
    // Loop through each element of the 2D array
    for (int i = 0; i <= m; i++) { 
        for (int j = 0; j <= n; j++) {	 
            if (i == 0 || j == 0) 
                L[i][j] = 0;  // Base case: If either string is empty, LCS length is 0
            else if (str1.at(i-1) == str2.at(j-1)) 
                L[i][j] = L[i-1][j-1] + 1;  // If characters match, extend LCS length by 1
            else
                L[i][j] = max(L[i-1][j], L[i][j-1]);  // If characters don't match, take the maximum of LCS lengths without considering the current characters
        } 
    } 
      
    // Return the minimum number of operations required
    // Total length of both strings - 2 times the length of LCS (because each LCS character doesn't need an operation)
    return m + n - 2 * L[m][n];
}
