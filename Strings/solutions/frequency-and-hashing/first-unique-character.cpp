#include <array>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

char firstNonRepeatingCharacter(const string& s) {
    if (s.empty()) return '\0';

    array<int, 256> freq{};
    for (unsigned char c : s) ++freq[c];

    for (unsigned char c : s) {
        if (freq[c] == 1) return static_cast<char>(c);
    }
    return s[0]; // Preserves the original note's fallback convention.
}
