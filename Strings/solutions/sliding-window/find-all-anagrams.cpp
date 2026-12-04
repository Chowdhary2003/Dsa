#include <array>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

vector<int> findAnagrams(const string& s, const string& p) {
    if (p.empty() || p.size() > s.size()) return {};

    array<int, 26> need{}, window{};
    for (char c : p) ++need[c - 'a'];

    vector<int> result;
    const size_t width = p.size();
    for (size_t i = 0; i < s.size(); ++i) {
        ++window[s[i] - 'a'];

        if (i >= width) {
            --window[s[i - width] - 'a'];
        }
        if (i + 1 >= width && window == need) {
            result.push_back(static_cast<int>(i + 1 - width));
        }
    }
    return result;
}
