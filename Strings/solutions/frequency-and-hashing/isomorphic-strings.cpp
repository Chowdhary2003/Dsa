#include <string>
#include <unordered_map>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

bool isIsomorphic(const string& s, const string& t) {
    // If the strings have different lengths, they cannot be isomorphic
    if (s.length() != t.length()) {
        return false;
    }

    // Hash maps to store character mappings
    unordered_map<char, char> map_s_to_t;
    unordered_map<char, char> map_t_to_s;

    for (size_t i = 0; i < s.length(); ++i) {
        char char_s = s[i];
        char char_t = t[i];

        // Check if there's an existing mapping from s -> t
        if (map_s_to_t.count(char_s)) {
            if (map_s_to_t[char_s] != char_t) {
                return false;  // Mismatch found
            }
        } else {
            map_s_to_t[char_s] = char_t;
        }

        // Check if there's an existing mapping from t -> s
        if (map_t_to_s.count(char_t)) {
            if (map_t_to_s[char_t] != char_s) {
                return false;  // Mismatch found
            }
        } else {
            map_t_to_s[char_t] = char_s;
        }
    }

    return true;  // No mismatches, the strings are isomorphic
}
