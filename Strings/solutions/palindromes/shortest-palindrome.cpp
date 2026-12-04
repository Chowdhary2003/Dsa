#include <algorithm>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string shortestPalindrome(const string& s) {
    if (s.empty()) return "";

    // Map every input byte to [0,255] and use 256 as a separator not in that range.
    vector<int> sequence;
    sequence.reserve(s.size() * 2 + 1);
    for (unsigned char c : s) sequence.push_back(c);
    sequence.push_back(256);
    for (auto it = s.rbegin(); it != s.rend(); ++it) {
        sequence.push_back(static_cast<unsigned char>(*it));
    }

    vector<int> lps(sequence.size(), 0);
    for (size_t i = 1, len = 0; i < sequence.size();) {
        if (sequence[i] == sequence[len]) {
            lps[i++] = static_cast<int>(++len);
        } else if (len > 0) {
            len = static_cast<size_t>(lps[len - 1]);
        } else {
            lps[i++] = 0;
        }
    }

    const size_t palindromicPrefixLength = static_cast<size_t>(lps.back());
    string prefixToAdd = s.substr(palindromicPrefixLength);
    reverse(prefixToAdd.begin(), prefixToAdd.end());
    return prefixToAdd + s;
}
