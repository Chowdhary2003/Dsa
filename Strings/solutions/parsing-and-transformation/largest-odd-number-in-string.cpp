#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string largestOddSubstring(const string& num) {
    for (size_t i = num.size(); i > 0; --i) {
        const char c = num[i - 1];
        if (c >= '0' && c <= '9' && ((c - '0') % 2 != 0)) {
            return num.substr(0, i);
        }
    }
    return "";
}
