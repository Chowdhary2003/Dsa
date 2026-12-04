# Search for Anagram Substring

> **Pattern:** Fixed-size window + character frequencies  
> **Review status:** Needs first active-recall review  
> **Source:** Original repository note; implementation retained with documented safety fixes

## Problem

Given a text string and a pattern string, find the starting indices of substrings in the text that are anagrams of the pattern. (Problem description inferred from the function name and implementation.)

## When to recognize this pattern

Find every substring of a fixed length whose character multiset matches a pattern.

## Core idea

Keep a frequency vector for the pattern and the current text window. Each slide adds one entering character and removes one leaving character. Equal frequency vectors mean the window is an anagram.

## Window / data-structure invariant

strMap represents exactly the current m-character window; ptnMap represents the pattern.

## Worked example

Pattern "AB" and text "BAAB": the first window "BA" has the same A/B counts, so index 0 is recorded. Slide to "AA" (not a match), then "AB" (match at index 2).

## Complexity

O(26*n) = O(n) time for the fixed uppercase-English alphabet; O(1) auxiliary space.

## Implementation

```cpp
#include <string>
#include <vector>

using namespace std;

/*
    Time complexity: O(N)
    Space complexity: O(K)

    Where 'N' is number of characters,
    in given text 'STR' and 'K' is number of elements,
    in 'ANSWER' sequence.
*/

vector<int> findAnagramsIndices(string str, string ptn, int n, int m)
{
    vector<int> answer;
    if (n != static_cast<int>(str.size()) || m != static_cast<int>(ptn.size()) || m <= 0 || m > n) {
        return answer;
    }
    // This implementation uses 26 buckets and therefore requires uppercase A-Z.
    for (char c : str) if (c < 'A' || c > 'Z') return answer;
    for (char c : ptn) if (c < 'A' || c > 'Z') return answer;

    // Array to store frequeny of character.
    vector<int> strMap(26, 0);
    vector<int> ptnMap(26, 0);

    /*
       If 'A' character in 'st'
       then we will increase value of 'strMap[0]'
       and character is 'B' then value of 'strMpa[1]' will increase.
    */
    for (int i = 0; i < m; i++) {
        ptnMap[ptn[i] - 65] += 1;

        strMap[str[i] - 65] += 1;
    }

    // To check starting substring is anagram or not.
    bool flag = true;
    for (int j = 0; j < 26; j++) {
        if (strMap[j] != ptnMap[j]) {
            flag = false;
            break;
        }
    }

    if (flag) {
        answer.push_back(0);
    }

    for (int i = m; i < n; i++) {
        strMap[str[i] - 65] += 1;

        strMap[str[i - m] - 65] -= 1;

        bool flag = true;
        for (int j = 0; j < 26; j++) {
            if (strMap[j] != ptnMap[j]) {
                flag = false;
                break;
            }
        }

        // If index 'i-m+1' to 'i' substring is anagram with 'ptr'.
        if (flag) {
            answer.push_back(i - m + 1);
        }
    }

    return answer;
}
```

## Edge cases and assumptions

The implementation assumes uppercase A-Z, and that n and m match the supplied string lengths. It must guard m <= 0 and m > n before indexing. The 26-bin comparison is constant work only because the alphabet size is fixed.

## Original examples

The uploaded note did not include explicit test cases. Add at least one normal case and one boundary case when practising this problem.

## Active-recall prompts

- [ ] Why is anagram equality about frequencies rather than sorted order?
- [ ] Which character enters and which leaves on a slide?
- [ ] Why is O(26n) reported as O(n)?


## Revision log

| Review date | Recall (0–2) | What I forgot / got wrong | Next review |
|---|---:|---|---|
| — | — | Not reviewed yet | Schedule after first solve |

> **Recall score:** 0 = could not reproduce the idea; 1 = partial / needed hints; 2 = explained and implemented independently.
