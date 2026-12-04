#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string longestCommonPrefix(const vector<string>& strs) {
    if (strs.empty()) return "";  // Edge case: if the vector is empty, return an empty string.

    // Start by assuming the first string is the common prefix.
    string prefix = strs[0];

    // Compare the prefix with each string in the array.
    for (const auto& str : strs) {
        // Compare the prefix with the current string
        size_t i = 0;
        while (i < prefix.size() && i < str.size() && prefix[i] == str[i]) {
            ++i;
        }
        prefix = prefix.substr(0, i);  // Update prefix to the matched portion
        if (prefix.empty()) return "";  // If no common prefix, return an empty string.
    }

    return prefix;
}
