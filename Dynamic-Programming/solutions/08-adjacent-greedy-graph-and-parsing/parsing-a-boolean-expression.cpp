// Problem: Parsing A Boolean Expression
// Extracted from the final C++ implementation block in problem-notes/08-adjacent-greedy-graph-and-parsing/parsing-a-boolean-expression.md.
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
#include <vector>
#include <stack>

bool evaluateExpression(const string& expression) {
    stack<bool> evalStack;
    int idx = 0;

    // Helper function to evaluate the current character or subexpression
    function<bool()> parseExpr = [&]() {
        char current = expression[idx];

        if (current == 't') {
            idx++;  // Skip 't'
            return true;
        }
        if (current == 'f') {
            idx++;  // Skip 'f'
            return false;
        }

        if (current == '!') {
            idx++;  // Skip '!'
            idx++;  // Skip '('
            bool result = !parseExpr();  // Recursive call to handle inner expression
            idx++;  // Skip ')'
            return result;
        }

        if (current == '&' || current == '|') {
            char op = current;
            idx++;  // Skip '&' or '|'
            idx++;  // Skip '('
            
            // Handle the first subexpression
            bool result = parseExpr();
            
            // Handle the rest of the subexpressions
            while (expression[idx] == ',') {
                idx++;  // Skip ','
                bool subExprResult = parseExpr();
                result = (op == '&') ? (result && subExprResult) : (result || subExprResult);
            }
            
            idx++;  // Skip ')'
            return result;
        }
        
        return false;  // Default case
    };

    return parseExpr();  // Start parsing the expression
}
