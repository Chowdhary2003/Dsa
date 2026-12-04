#include <algorithm>
#include <string>
#include <unordered_map>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

int lengthOfLongestSubstring(const string& s) {
    unordered_map<unsigned char, int> lastSeen;
    int left = 0;
    int best = 0;

    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        const auto c = static_cast<unsigned char>(s[right]);
        auto it = lastSeen.find(c);
        if (it != lastSeen.end() && it->second >= left) {
            left = it->second + 1;
        }
        lastSeen[c] = right;
        best = max(best, right - left + 1);
    }
    return best;
}
