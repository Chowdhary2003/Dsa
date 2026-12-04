#include <array>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <string>
#include <array>

class Solution {
public:
    bool canConstruct(const std::string& ransomNote, const std::string& magazine) {
        // Since problem is about letters, use fixed size array for counts (assuming lowercase English)
        std::array<int, 26> letterCount{};
        
        // Count letters in magazine
        for (char ch : magazine) {
            ++letterCount[ch - 'a'];
        }

        // Check each letter in ransomNote, decrementing count, fail if insufficient
        for (char ch : ransomNote) {
            if (--letterCount[ch - 'a'] < 0) {
                return false; // Not enough letters
            }
        }
        return true;
    }
};
