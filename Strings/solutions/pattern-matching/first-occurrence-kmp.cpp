#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

class Solution {
public:
    int strStr(const string& haystack, const string& needle) {
        if (needle.empty()) return 0;
        if (needle.size() > haystack.size()) return -1;

        vector<int> lps(needle.size(), 0);
        for (size_t i = 1, len = 0; i < needle.size();) {
            if (needle[i] == needle[len]) {
                lps[i++] = static_cast<int>(++len);
            } else if (len > 0) {
                len = static_cast<size_t>(lps[len - 1]);
            } else {
                lps[i++] = 0;
            }
        }

        size_t i = 0, j = 0;
        while (i < haystack.size()) {
            if (haystack[i] == needle[j]) {
                ++i;
                if (++j == needle.size()) return static_cast<int>(i - j);
            } else if (j > 0) {
                j = static_cast<size_t>(lps[j - 1]);
            } else {
                ++i;
            }
        }
        return -1;
    }
};
