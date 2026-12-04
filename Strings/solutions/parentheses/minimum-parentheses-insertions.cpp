#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <string>

class Solution {
public:
    int minAddToMakeValid(const string& s) {
        int balance = 0;  // Tracks unmatched '('
        int insertions = 0;  // Tracks unmatched ')'
        
        for (char ch : s) {
            if (ch == '(') {
                ++balance;
            } else { // ch == ')'
                if (balance > 0) {
                    --balance; // Match with an open '('
                } else {
                    ++insertions; // Need to insert a '('
                }
            }
        }
        
        // Remaining '(' need ')' to balance
        return insertions + balance;
    }
};
