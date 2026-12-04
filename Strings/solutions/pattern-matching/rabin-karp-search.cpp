#include <cstdint>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

vector<int> stringMatch(const string& text, const string& pattern) {
    const size_t n = text.size(), m = pattern.size();
    vector<int> occurrences;

    if (m == 0) {
        for (size_t i = 0; i <= n; ++i) occurrences.push_back(static_cast<int>(i));
        return occurrences;
    }
    if (m > n) return {};

    // uint64_t overflow is defined modulo 2^64; verify every hash match.
    constexpr uint64_t base = 257;
    uint64_t patternHash = 0, windowHash = 0, highPower = 1;
    for (size_t i = 0; i < m; ++i) {
        patternHash = patternHash * base + static_cast<unsigned char>(pattern[i]);
        windowHash = windowHash * base + static_cast<unsigned char>(text[i]);
        if (i + 1 < m) highPower *= base;
    }

    for (size_t start = 0; start + m <= n; ++start) {
        if (windowHash == patternHash &&
            text.compare(start, m, pattern) == 0) {
            occurrences.push_back(static_cast<int>(start));
        }

        if (start + m < n) {
            windowHash -= static_cast<uint64_t>(static_cast<unsigned char>(text[start])) * highPower;
            windowHash = windowHash * base + static_cast<unsigned char>(text[start + m]);
        }
    }
    return occurrences;
}
