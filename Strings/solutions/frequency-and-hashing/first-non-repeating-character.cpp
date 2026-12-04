#include <array>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

char firstUniqueChar(const string& s) {
    if (s.empty()) return '\0';

    array<int, 256> freq{};
    for (unsigned char c : s) ++freq[c];

    for (unsigned char c : s) {
        if (freq[c] == 1) return static_cast<char>(c);
    }
    return s[0]; // Preserves the source note's fallback convention.
}
