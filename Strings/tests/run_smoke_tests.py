#!/usr/bin/env python3
"""Compile and run focused boundary/regression tests for selected solutions."""
from pathlib import Path
import subprocess
import tempfile

ROOT = Path(__file__).resolve().parents[1]
CASES = [
    ('next_palindrome', 'palindromes', 'next-palindrome', '\nint main() {\n    assert(nextPalindrome("9") == "11");\n    assert(nextPalindrome("99") == "101");\n    assert(nextPalindrome("123") == "131");\n    assert(nextPalindrome("12932") == "13031");\n    assert(nextPalindrome("") == "");\n}\n'),
    ('exact_k_distinct', 'sliding-window', 'count-substrings-exactly-k-distinct', '\nint main() {\n    assert(countSubStrings("pqpqs", 2) == 7);\n    assert(countSubStrings("abc", 0) == 0);\n    assert(countSubStrings("abc", 27) == 0);\n}\n'),
    ('kmp', 'pattern-matching', 'kmp-search', '\nint main() {\n    assert(findPattern("", "abc"));\n    assert(findPattern("ABABC", "ABABABC"));\n    assert(!findPattern("ABABD", "ABABABC"));\n    assert(findPattern("aaa", "aaaa"));\n}\n'),
    ('compare_versions', 'parsing-and-transformation', 'compare-version-numbers', '\nint main() {\n    assert(compareVersion("1.01", "1.001") == 0);\n    assert(compareVersion("1.0", "1.0.0") == 0);\n    assert(compareVersion("1.9000000000000000000002", "1.9") == 1);\n    assert(compareVersion("0.1", "1.1") == -1);\n}\n'),
    ('happy_prefix', 'pattern-matching', 'longest-happy-prefix', '\nint main() {\n    assert(longestPrefix("") == "");\n    assert(longestPrefix("level") == "l");\n    assert(longestPrefix("ababab") == "abab");\n    assert(longestPrefix("abcd") == "");\n}\n'),
    ('all_anagrams', 'sliding-window', 'find-all-anagrams', '\nint main() {\n    assert(findAnagrams("cbaebabacd", "abc") == vector<int>({0, 6}));\n    assert(findAnagrams("abc", "") == vector<int>({}));\n    assert(findAnagrams("ab", "abc").empty());\n}\n'),
    ('rabin_karp', 'pattern-matching', 'rabin-karp-search', '\nint main() {\n    assert(stringMatch("aaaaa", "aa") == vector<int>({0, 1, 2, 3}));\n    assert(stringMatch("abc", "long").empty());\n    assert(stringMatch("abc", "").size() == 4);\n}\n'),
    ('shortest_palindrome', 'palindromes', 'shortest-palindrome', '\nint main() {\n    assert(shortestPalindrome("") == "");\n    assert(shortestPalindrome("aacecaaa") == "aaacecaaa");\n    assert(shortestPalindrome("abcd") == "dcbabcd");\n    assert(shortestPalindrome("ab#") == "#bab#");\n}\n'),
    ('atoi', 'parsing-and-transformation', 'string-to-integer-atoi', '\nint main() {\n    assert(myAtoi("42") == 42);\n    assert(myAtoi("   -42x") == -42);\n    assert(myAtoi("-2147483648") == INT_MIN);\n    assert(myAtoi("2147483648") == INT_MAX);\n    assert(myAtoi("words") == 0);\n}\n'),
    ('longest_substring', 'sliding-window', 'longest-substring-without-repeats', '\nint main() {\n    assert(lengthOfLongestSubstring("") == 0);\n    assert(lengthOfLongestSubstring("abba") == 2);\n    assert(lengthOfLongestSubstring("abcabcbb") == 3);\n    assert(lengthOfLongestSubstring("bbbbb") == 1);\n}\n'),
    ('z_algorithm', 'pattern-matching', 'z-algorithm', '\nint main() {\n    assert(countPatternOccurrences("aaaaa", "aa") == 4);\n    assert(countPatternOccurrences("#a#a", "#a") == 2);\n    assert(countPatternOccurrences("abc", "long") == 0);\n    assert(countPatternOccurrences("abc", "") == 4);\n}\n'),
    ('roman_numerals', 'parsing-and-transformation', 'roman-numerals', '\nint main() {\n    assert(romanToInt("MCMXCIV") == 1994);\n    assert(intToRoman(1994) == "MCMXCIV");\n    assert(intToRoman(3999) == "MMMCMXCIX");\n    assert(intToRoman(4) == "IV");\n}\n'),
    ('beauty_sum', 'sliding-window', 'sum-of-substring-beauty', '\nint main() {\n    assert(sumOfBeauty("aabcb") == 5);\n    assert(sumOfBeauty("a") == 0);\n    assert(sumOfBeauty("") == 0);\n}\n'),
    ('time_map', 'design-and-data-structures', 'time-based-key-value-store', '\nint main() {\n    TimeMap tm;\n    tm.set("foo", "bar", 1);\n    tm.set("foo", "bar2", 4);\n    assert(tm.get("foo", 1) == "bar");\n    assert(tm.get("foo", 3) == "bar");\n    assert(tm.get("foo", 4) == "bar2");\n    assert(tm.get("missing", 5) == "");\n}\n'),
    ('rotation', 'pattern-matching', 'string-rotation', '\nint main() {\n    assert(canBeShifted("abcde", "cdeab"));\n    assert(!canBeShifted("abcde", "abced"));\n    assert(canBeShifted("", ""));\n}\n'),
    ('reverse_words', 'parsing-and-transformation', 'reverse-words', '\nint main() {\n    assert(reverseWords("  the sky  is blue ") == "blue is sky the");\n    assert(reverseWords("") == "");\n    assert(reverseWords("single") == "single");\n}\n'),
]

def main():
    compiler = "g++"
    passed = 0
    with tempfile.TemporaryDirectory(prefix="strings-smoke-") as tmp:
        tmp = Path(tmp)
        for name, category, slug, body in CASES:
            solution = ROOT / "solutions" / category / f"{slug}.cpp"
            source = tmp / f"{name}.cpp"
            executable = tmp / name
            source.write_text(f'#include "{solution.as_posix()}"\n#include <cassert>\nint main_test_placeholder();\n' + body, encoding="utf-8")
            compile_result = subprocess.run(
                [compiler, "-std=c++17", "-O2", "-Wall", "-Wextra", "-Wpedantic", str(source), "-o", str(executable)],
                text=True, capture_output=True
            )
            if compile_result.returncode:
                raise SystemExit(f"[COMPILE FAIL] {name}\n{compile_result.stdout}{compile_result.stderr}")
            run_result = subprocess.run([str(executable)], text=True, capture_output=True)
            if run_result.returncode:
                raise SystemExit(f"[TEST FAIL] {name}\n{run_result.stdout}{run_result.stderr}")
            print(f"[PASS] {name}")
            passed += 1
    print(f"Passed {passed}/{len(CASES)} focused smoke-test groups.")

if __name__ == "__main__":
    main()
