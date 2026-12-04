#include <string>
#include <unordered_map>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <string>
#include <unordered_map>

class Solution {
public:
    int longestPalindrome(const std::string& s) {
        std::unordered_map<char, int> freq;
        for (char ch : s) {
            ++freq[ch];
        }

        int length = 0;
        bool odd_found = false;

        for (const auto& [ch, count] : freq) {
            length += (count / 2) * 2; // add the largest even number <= count
            if (count % 2 == 1) {
                odd_found = true;
            }
        }

        if (odd_found) {
            ++length; // add 1 center character if any odd count exists
        }

        return length;
    }
};
