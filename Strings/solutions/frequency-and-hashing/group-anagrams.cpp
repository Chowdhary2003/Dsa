#include <algorithm>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

vector<vector<string>> groupAnagrams(const vector<string>& inputStr) {
    // Hash map to store groups, key = sorted version of the string
    unordered_map<string, vector<string>> anagramGroups;

    for (const auto& str : inputStr) {
        string sortedStr = str;               // Make a copy to sort
        sort(sortedStr.begin(), sortedStr.end());  // O(k log k), k = str.size()
        anagramGroups[sortedStr].push_back(str);   // Group by sorted key
    }

    // Extract grouped anagrams into a result vector
    vector<vector<string>> result;
    for (auto& [_, group] : anagramGroups) {
        result.push_back(move(group));
    }

    return result;
}
