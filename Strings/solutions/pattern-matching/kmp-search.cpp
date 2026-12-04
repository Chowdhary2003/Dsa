#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

bool findPattern(const string& pattern, const string& text) {
    if (pattern.empty()) return true;
    if (pattern.size() > text.size()) return false;

    vector<int> lps(pattern.size(), 0);
    for (size_t i = 1, len = 0; i < pattern.size();) {
        if (pattern[i] == pattern[len]) {
            lps[i++] = static_cast<int>(++len);
        } else if (len > 0) {
            len = static_cast<size_t>(lps[len - 1]);
        } else {
            lps[i++] = 0;
        }
    }

    size_t i = 0, j = 0;
    while (i < text.size()) {
        if (text[i] == pattern[j]) {
            ++i;
            if (++j == pattern.size()) return true;
        } else if (j > 0) {
            j = static_cast<size_t>(lps[j - 1]);
        } else {
            ++i;
        }
    }
    return false;
}
