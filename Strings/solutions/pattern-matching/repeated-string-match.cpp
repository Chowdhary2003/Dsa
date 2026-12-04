#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

int repeatedStringMatch(const string& a, const string& b) {
    if (b.empty()) return 0;
    if (a.empty()) return -1;

    string repeated;
    repeated.reserve(b.size() + a.size());

    int count = 0;
    while (repeated.size() < b.size()) {
        repeated += a;
        ++count;
    }

    if (repeated.find(b) != string::npos) return count;
    repeated += a;
    if (repeated.find(b) != string::npos) return count + 1;
    return -1;
}
