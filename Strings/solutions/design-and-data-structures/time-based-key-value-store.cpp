#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

class TimeMap {
private:
    unordered_map<string, vector<pair<int, string>>> store;

public:
    // Contract: set calls for each key arrive in strictly increasing timestamp order.
    void set(const string& key, const string& value, int timestamp) {
        store[key].emplace_back(timestamp, value);
    }

    string get(const string& key, int timestamp) const {
        auto it = store.find(key);
        if (it == store.end()) return "";

        const auto& entries = it->second;
        auto ub = upper_bound(
            entries.begin(), entries.end(), timestamp,
            [](int ts, const pair<int, string>& entry) {
                return ts < entry.first;
            }
        );
        if (ub == entries.begin()) return "";
        return prev(ub)->second;
    }
};
