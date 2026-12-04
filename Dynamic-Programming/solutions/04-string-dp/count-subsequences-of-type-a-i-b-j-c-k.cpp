// Problem: Count subsequences of type a^i, b^j, c^k
// Extracted from the final C++ implementation block in problem-notes/04-string-dp/count-subsequences-of-type-a-i-b-j-c-k.md.
// This is a judge-style snippet: add a main() or platform wrapper when running locally.

#include <algorithm>
#include <array>
#include <cmath>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

#include <iostream>
#include <string>

constexpr static int MOD = 1'000'000'007;

int countSubsequences(const std::string& s) {
    long long countA = 0;    // Subsequences with only 'a's
    long long countAB = 0;   // Subsequences with 'a's followed by 'b's
    long long countABC = 0;  // Subsequences with 'a's followed by 'b's followed by 'c's

    for (char ch : s) {
        if (ch == 'a') {
            // New 'a' can start a subsequence or extend existing 'a' subsequences
            countA = (2 * countA + 1) % MOD;
        } else if (ch == 'b') {
            // New 'b' can extend 'a' subsequences to 'ab' subsequences or extend existing 'ab' subsequences
            countAB = (2 * countAB + countA) % MOD;
        } else if (ch == 'c') {
            // New 'c' can extend 'ab' subsequences to 'abc' subsequences or extend existing 'abc' subsequences
            countABC = (2 * countABC + countAB) % MOD;
        }
        // Ignore other characters (if any)
    }
    return static_cast<int>(countABC);
}
