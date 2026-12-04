#include <limits>
#include <string>
#include <unordered_map>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <string>
#include <unordered_map>
#include <limits>

class Solution {
public:
    string minWindow(const string& s, const string& t) {
        if (t.empty() || s.empty() || t.size() > s.size()) return "";

        unordered_map<char, int> need;
        for (char c : t) need[c]++;

        int required = (int)need.size();
        int formed = 0;

        // window counts chars
        unordered_map<char, int> windowCounts;

        int left = 0, right = 0;
        int minLen = numeric_limits<int>::max();
        int minStart = 0;

        while (right < (int)s.size()) {
            char c = s[right];
            windowCounts[c]++;

            // Check if current char fulfills a needed frequency
            if (need.count(c) && windowCounts[c] == need[c]) {
                formed++;
            }

            // Try to contract the window until it stops being 'desirable'
            while (left <= right && formed == required) {
                if (right - left + 1 < minLen) {
                    minLen = right - left + 1;
                    minStart = left;
                }

                char leftChar = s[left];
                windowCounts[leftChar]--;
                if (need.count(leftChar) && windowCounts[leftChar] < need[leftChar]) {
                    formed--;
                }
                left++;
            }

            right++;
        }

        return minLen == numeric_limits<int>::max() ? "" : s.substr(minStart, minLen);
    }
};
