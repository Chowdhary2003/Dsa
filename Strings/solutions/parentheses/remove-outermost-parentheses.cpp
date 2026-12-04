#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string removeOuterParentheses(const string& s) {
    string result;
    int balance = 0;
    
    for (char c : s) {
        if (c == '(') {
            // If balance > 0, it's not the outermost '('
            if (balance > 0) {
                result += c;
            }
            balance++;
        } else {
            balance--;
            // If balance > 0, it's not the outermost ')'
            if (balance > 0) {
                result += c;
            }
        }
    }
    
    return result;
}
