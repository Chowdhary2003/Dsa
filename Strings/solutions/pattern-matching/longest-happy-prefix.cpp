#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string longestPrefix(const string& s) {
    if (s.empty()) return "";

    vector<int> lps(s.size(), 0);
    for (size_t i = 1, len = 0; i < s.size();) {
        if (s[i] == s[len]) {
            lps[i++] = static_cast<int>(++len);
        } else if (len > 0) {
            len = static_cast<size_t>(lps[len - 1]);
        } else {
            lps[i++] = 0;
        }
    }
    return s.substr(0, static_cast<size_t>(lps.back()));
}
