// Problem: Count Binary Strings With No Consecutive 1s
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/count-binary-strings-with-no-consecutive-1s.md.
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

class Solution {
public:
    static constexpr int MOD = 1'000'000'007;

    using matrix = long long[2][2];

    // Multiply two 2x2 matrices modulo MOD
    void multiply(const matrix &a, const matrix &b, matrix &res) {
        long long temp[2][2] = {{0, 0}, {0, 0}};
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j)
                for (int k = 0; k < 2; ++k) {
                    temp[i][j] += (a[i][k] * b[k][j]) % MOD;
                    temp[i][j] %= MOD;
                }
        for (int i = 0; i < 2; ++i)
            for (int j = 0; j < 2; ++j)
                res[i][j] = temp[i][j];
    }

    // Fast exponentiation of 2x2 matrix
    void matrixPower(matrix &base, long long exp, matrix &res) {
        // Initialize result as identity matrix
        res[0][0] = 1; res[0][1] = 0;
        res[1][0] = 0; res[1][1] = 1;

        matrix temp;
        while (exp > 0) {
            if (exp & 1) {
                multiply(res, base, temp);
                for (int i = 0; i < 2; ++i)
                    for (int j = 0; j < 2; ++j)
                        res[i][j] = temp[i][j];
            }
            multiply(base, base, temp);
            for (int i = 0; i < 2; ++i)
                for (int j = 0; j < 2; ++j)
                    base[i][j] = temp[i][j];
            exp >>= 1;
        }
    }

    int countStrings(long long int N) {
        if (N == 1) return 2;
        if (N == 2) return 3;

        matrix base = {{1, 1}, {1, 0}};
        matrix result;
        matrixPower(base, N - 2, result);

        // dp[N] = result[0][0] * dp[2] + result[0][1] * dp[1]
        long long ans = (result[0][0] * 3 + result[0][1] * 2) % MOD;
        return static_cast<int>(ans);
    }
};
