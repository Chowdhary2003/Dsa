#include <cctype>
#include <climits>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

char kThCharaterOfDecryptedString(const string& s, long long k) {
    if (k <= 0) return '\0';

    size_t i = 0;
    while (i < s.size()) {
        const size_t blockStart = i;
        while (i < s.size() && s[i] >= 'a' && s[i] <= 'z') ++i;
        const size_t blockLength = i - blockStart;
        if (blockLength == 0) return '\0';

        if (i == s.size() || !isdigit(static_cast<unsigned char>(s[i]))) return '\0';

        long long repeats = 0;
        while (i < s.size() && isdigit(static_cast<unsigned char>(s[i]))) {
            const int digit = s[i++] - '0';
            if (repeats > (LLONG_MAX - digit) / 10) {
                repeats = LLONG_MAX;
            } else {
                repeats = repeats * 10 + digit;
            }
        }

        long long expandedLength;
        if (repeats > LLONG_MAX / static_cast<long long>(blockLength)) {
            expandedLength = LLONG_MAX;
        } else {
            expandedLength = repeats * static_cast<long long>(blockLength);
        }

        if (k > expandedLength) {
            k -= expandedLength;
            continue;
        }

        const size_t offset = static_cast<size_t>((k - 1) % static_cast<long long>(blockLength));
        return s[blockStart + offset];
    }
    return '\0'; // k exceeds the decoded length or the encoding is malformed.
}
