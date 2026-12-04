#include <array>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string frequencySort(const string& s) {
    array<int, 256> count{};
    for (unsigned char c : s) ++count[c];

    vector<vector<unsigned char>> buckets(s.size() + 1);
    for (size_t c = 0; c < count.size(); ++c) {
        if (count[c] > 0) buckets[count[c]].push_back(static_cast<unsigned char>(c));
    }

    string result;
    result.reserve(s.size());
    for (size_t freq = buckets.size(); freq > 0; --freq) {
        for (unsigned char c : buckets[freq - 1]) {
            result.append(freq - 1, static_cast<char>(c));
        }
    }
    return result;
}
