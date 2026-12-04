#include <algorithm>
#include <array>
#include <climits>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

int sumOfBeauty(const string& s) {
    long long totalBeauty = 0;
    for (size_t left = 0; left < s.size(); ++left) {
        array<int, 256> freq{};
        for (size_t right = left; right < s.size(); ++right) {
            ++freq[static_cast<unsigned char>(s[right])];
            int minPositive = INT_MAX;
            int maxFrequency = 0;
            for (int count : freq) {
                if (count > 0) {
                    minPositive = min(minPositive, count);
                    maxFrequency = max(maxFrequency, count);
                }
            }
            totalBeauty += maxFrequency - minPositive;
        }
    }
    return static_cast<int>(totalBeauty);
}
