#include <array>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

static int countSubstringsAtMostK(const string& s, int k) {
    if (k < 0) return 0;

    array<int, 26> freq{};
    int distinct = 0;
    int left = 0;
    int total = 0;

    for (int right = 0; right < static_cast<int>(s.size()); ++right) {
        const int incoming = s[right] - 'a';
        ++freq[incoming];
        if (freq[incoming] == 1) ++distinct;

        while (distinct > k) {
            const int outgoing = s[left++] - 'a';
            --freq[outgoing];
            if (freq[outgoing] == 0) --distinct;
        }
        total += right - left + 1;
    }
    return total;
}

int countSubStrings(const string& s, int k) {
    if (k <= 0 || k > 26) return 0;
    return countSubstringsAtMostK(s, k) - countSubstringsAtMostK(s, k - 1);
}
