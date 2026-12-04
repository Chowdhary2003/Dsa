// Problem: Longest String Chain
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/longest-string-chain.md.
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

#include <iostream>
#include <vector>
#include <unordered_map>
#include <string>
#include <algorithm>

using namespace std;

int longestStrChain(vector<string>& words) {
    // Step 1: Sort words by length
    sort(words.begin(), words.end(), [](const string& a, const string& b) {
        return a.size() < b.size();
    });
    
    // Step 2: Initialize DP map to store the longest chain length for each word
    unordered_map<string, int> dp;
    int maxChainLength = 1;  // At least every word is a chain of length 1
    
    // Step 3: Process each word
    for (const string& word : words) {
        dp[word] = 1;  // The word itself can be a chain of length 1
        
        // Step 4: Check all possible predecessors by removing one character at a time
        for (int i = 0; i < word.size(); ++i) {
            string predecessor = word.substr(0, i) + word.substr(i + 1);  // Remove character at index i
            
            if (dp.find(predecessor) != dp.end()) {
                dp[word] = max(dp[word], dp[predecessor] + 1);  // Update chain length
            }
        }
        
        // Update the overall maximum chain length
        maxChainLength = max(maxChainLength, dp[word]);
    }
    
    return maxChainLength;
}
