#include <string>
#include <utility>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

string countAndSay(int n) {
    if (n <= 0) return "";

    string result = "1";
    for (int step = 1; step < n; ++step) {
        string next;
        for (size_t i = 0; i < result.size();) {
            const char current = result[i];
            size_t j = i;
            while (j < result.size() && result[j] == current) ++j;

            next += to_string(j - i);
            next += current;
            i = j;
        }
        result = move(next);
    }
    return result;
}
