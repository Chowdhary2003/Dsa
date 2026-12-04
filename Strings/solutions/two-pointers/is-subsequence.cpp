#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <string>

bool isSubsequence(const string& str1, const string& str2) {
    size_t i = 0; // Index for str1
    size_t j = 0; // Index for str2

    while (i < str1.size() && j < str2.size()) {
        if (str1[i] == str2[j]) {
            ++i; // Move to next char in str1
        }
        ++j; // Always move in str2
    }

    return i == str1.size(); // True if all chars in str1 matched in order
}
