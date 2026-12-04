#include <array>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <array>
#include <string>

bool isAnagram(const std::string& s, const std::string& t) {
    if (s.size() != t.size()) return false;

    std::array<int, 256> freq{};  // zero-initialized

    for (std::size_t i = 0; i < s.size(); ++i) {
        ++freq[static_cast<unsigned char>(s[i])];
        --freq[static_cast<unsigned char>(t[i])];
    }

    // All frequencies must return to zero
    for (int count : freq) {
        if (count != 0) return false;
    }

    return true;
}
