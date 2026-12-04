#!/usr/bin/env python3
"""Compile the Markdown solutions together and run representative assertions."""
from __future__ import annotations

import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
COMPILER = shutil.which("g++") or shutil.which("clang++")
FENCE = re.compile(r"```cpp\s*\n(.*?)```", re.IGNORECASE | re.DOTALL)

TESTS = r'''
template <typename Function>
bool throwsException(Function function) {
    try {
        function();
    } catch (const std::exception&) {
        return true;
    }
    return false;
}

int main() {
    // Fundamentals
    assert(p_check_whether_a_given_number_is_even_or_odd::isEven(0));
    assert(!p_check_whether_a_given_number_is_even_or_odd::isEven(-3));
    assert(p_check_if_a_given_year_is_leap_year::isLeapYear(2000));
    assert(!p_check_if_a_given_year_is_leap_year::isLeapYear(1900));
    assert(p_find_the_largest_number_among_three_numbers::largestOfThree(-8, -2, -5) == -2);
    assert(p_compute_average_of_two_numbers_without_overflow::average(2000000000, 2000000001) == 2000000000.5);
    int left = 4, right = 9;
    p_swap_two_numbers_without_using_third_variable::swapWithoutTemporary(left, right);
    assert(left == 9 && right == 4);
    p_swap_two_numbers_without_using_third_variable::swapWithoutTemporary(left, left);
    assert(left == 9);
    std::ostringstream table;
    p_print_multiplication_table_of_a_number::printMultiplicationTable(5, 2, table);
    assert(table.str() == "5 x 1 = 5\n5 x 2 = 10\n");

    // Mathematics and number theory
    assert(p_armstrongs_number_or_not::isArmstrong(153));
    assert(p_armstrongs_number_or_not::isArmstrong(0));
    assert(!p_armstrongs_number_or_not::isArmstrong(123));
    assert(p_check_for_prime_number::isPrime(2));
    assert(p_check_for_prime_number::isPrime(97));
    assert(!p_check_for_prime_number::isPrime(1));
    assert(!p_check_for_prime_number::isPrime(100));
    assert(p_check_if_a_large_number_is_divisible_by_6_or_not::isDivisibleBy6("-12"));
    assert(!p_check_if_a_large_number_is_divisible_by_6_or_not::isDivisibleBy6("12x"));
    assert(!p_check_if_a_large_number_is_divisible_by_6_or_not::isDivisibleBy6("+"));
    assert(p_check_if_a_number_is_palindrome::isPalindrome(12321));
    assert(p_check_if_a_number_is_palindrome::isPalindrome(0));
    assert(!p_check_if_a_number_is_palindrome::isPalindrome(-121));
    assert(p_check_if_a_word_is_present_in_a_sentence::isWordPresent("one two three", "two"));
    assert(!p_check_if_a_word_is_present_in_a_sentence::isWordPresent("one two three", "tw"));
    assert(p_check_if_given_number_is_perfect_square::isPerfectSquare(3037000499LL * 3037000499LL));
    assert(!p_check_if_given_number_is_perfect_square::isPerfectSquare(15));
    assert(p_count_digits_in_num::countDigits(0) == 1);
    assert(p_count_digits_in_num::countDigits(INT64_MIN) == 19);
    assert(p_count_digits_that_divide_n_evenly::countDividingDigits(1012) == 3);
    assert(p_count_digits_that_divide_n_evenly::countDividingDigits(0) == 0);
    assert(p_count_vowels_in_a_string::countVowelsIterative("AEIOUxyz") == 5);
    assert(p_count_vowels_in_a_string::countVowelsRecursive("Geeksforgeeks") == 5);
    assert(p_difference_between_sum_of_the_squares_of_first_n_natural_numbers_and_square_of_sum::differenceOfSums(3) == 22);
    assert(throwsException([] { (void)p_difference_between_sum_of_the_squares_of_first_n_natural_numbers_and_square_of_sum::differenceOfSums(77936); }));
    const auto longest = p_display_the_longest_name::findLongestNames({"cat", "horse", "tiger", "ox"});
    assert((longest == std::vector<std::string>{"horse", "tiger"}));
    assert(p_factorial_of_a_number::factorialIterative(0) == 1);
    assert(p_factorial_of_a_number::factorialRecursive(5) == 120);
    assert(throwsException([] { (void)p_factorial_of_a_number::factorialIterative(21); }));
    assert(p_fibonacci_number::fibonacci(0) == 0);
    assert(p_fibonacci_number::fibonacci(10) == 55);
    assert(p_fibonacci_number::fibonacci(93) == 12200160415121876738ULL);
    assert(throwsException([] { (void)p_fibonacci_number::fibonacci(94); }));
    assert((p_find_all_factorial_numbers_less_than_or_equal_to_n::findFactorialNumbers(6) == std::vector<std::uint64_t>{1, 2, 6}));
    assert(p_gcd_of_two_numbers::gcdNonNegative(60, 36) == 12);
    assert(p_gcd_of_two_numbers::gcdNonNegative(0, 18) == 18);
    assert((p_lcm_and_gcd::calculateLcmAndGcd(14, 8) == std::make_pair<std::int64_t, std::int64_t>(56, 2)));
    assert((p_lcm_and_gcd::calculateLcmAndGcd(0, 8) == std::make_pair<std::int64_t, std::int64_t>(0, 8)));
    assert(p_lcm_of_two_numbers::lcm(5, 11) == 55);
    assert(p_lcm_of_two_numbers::lcm(0, 11) == 0);
    assert((p_print_all_prime_numbers_less_than_or_equal_to_n::generatePrimes(13) == std::vector<int>{2, 3, 5, 7, 11, 13}));
    assert(p_print_given_digit_in_words::digitsToWords(120) == "one two zero");
    assert(p_print_given_digit_in_words::digitsToWords(-42) == "minus four two");
    assert(p_reverse_digits_of_a_number_integer::reverseInteger(120) == 21);
    assert(p_reverse_digits_of_a_number_integer::reverseInteger(-123) == -321);
    assert(p_reverse_digits_of_a_number_integer::reverseInteger(1534236469) == 0);
    assert(p_sum_of_digits_of_a_number::sumOfDigits(INT64_MIN) == 89);

    // Recursion
    std::ostringstream ascending, descending, repeated;
    p_print_1_to_n_without_loop::printOneToN(5, ascending);
    p_print_n_to_1_without_loop::printNToOne(5, descending);
    p_print_a_name_n_times::printGFG(3, repeated);
    assert(ascending.str() == "1 2 3 4 5");
    assert(descending.str() == "5 4 3 2 1");
    assert(repeated.str() == "GFG GFG GFG");

    // Arrays and matrices
    assert(p_average_of_an_array::average({1, 2, 3, 4, 5}) == 3.0);
    assert(throwsException([] { (void)p_average_of_an_array::average({}); }));
    assert((p_count_odd_and_even::countOddEven({1, 2, 3, 4, 5}) == std::make_pair<std::size_t, std::size_t>(3, 2)));
    std::vector<std::vector<int>> matrix{{-9, -2}, {-8, -3}};
    assert(p_find_the_maximum_element_in_a_matrix::findMaxElement(matrix) == -2);
    assert(throwsException([] { (void)p_find_the_maximum_element_in_a_matrix::findMaxElement({}); }));
    std::vector<int> binary{0, 1, 0, 1, 1, 0};
    p_segregate_0s_and_1s_in_an_array::segregateZerosAndOnes(binary);
    assert((binary == std::vector<int>{0, 0, 0, 1, 1, 1}));

    // Strings
    assert(p_check_if_a_word_is_present_in_a_sentence::isWordPresent("red blue", "red"));
    assert(p_count_vowels_in_a_string::countVowelsIterative("rhythm") == 0);
    assert((p_display_the_longest_name::findLongestNames({"Ada", "Grace"}) == std::vector<std::string>{"Grace"}));

    std::cout << "PASS: representative runtime checks completed.\n";
    return 0;
}
'''


def main() -> int:
    if COMPILER is None:
        print("ERROR: Install g++ or clang++ to run runtime checks.", file=sys.stderr)
        return 2

    note_paths = sorted(path for folder in ROOT.glob("0*") for path in folder.glob("*.md"))
    include_lines: set[str] = {"#include <cassert>", "#include <cstdint>", "#include <iostream>", "#include <limits>", "#include <sstream>", "#include <stdexcept>", "#include <string>", "#include <utility>", "#include <vector>"}
    namespaces: list[str] = []
    expected = 34

    for note in note_paths:
        content = note.read_text(encoding="utf-8")
        matches = FENCE.findall(content)
        if len(matches) != 1:
            print(f"ERROR: expected exactly one C++ snippet in {note.relative_to(ROOT)}", file=sys.stderr)
            return 1
        snippet = matches[0]
        lines = []
        for line in snippet.splitlines():
            if line.startswith("#include "):
                include_lines.add(line.strip())
            else:
                lines.append(line)
        namespace = "p_" + re.sub(r"[^a-zA-Z0-9_]", "_", note.stem)
        namespaces.append(f"namespace {namespace} {{\n" + "\n".join(lines) + "\n}\n")

    if len(note_paths) != expected:
        print(f"ERROR: expected {expected} notes, found {len(note_paths)}", file=sys.stderr)
        return 1

    source = "\n".join(sorted(include_lines)) + "\n\n" + "\n".join(namespaces) + "\n" + TESTS
    with tempfile.TemporaryDirectory(prefix="dsa-runtime-check-") as temp_dir:
        temp = Path(temp_dir)
        cpp = temp / "runtime_tests.cpp"
        binary = temp / "runtime_tests"
        cpp.write_text(source, encoding="utf-8")
        compile_result = subprocess.run(
            [COMPILER, "-std=c++17", "-Wall", "-Wextra", "-Wpedantic", str(cpp), "-o", str(binary)],
            capture_output=True, text=True,
        )
        if compile_result.returncode != 0:
            print("ERROR: runtime test harness did not compile.", file=sys.stderr)
            print(compile_result.stdout + compile_result.stderr, file=sys.stderr)
            return 1
        run_result = subprocess.run([str(binary)], capture_output=True, text=True)
        if run_result.returncode != 0:
            print("FAIL: runtime assertions failed.", file=sys.stderr)
            print(run_result.stdout + run_result.stderr, file=sys.stderr)
            return 1
        print(run_result.stdout.strip())
        print(f"Compiled and exercised all {expected} note solutions in a temporary test harness.")
        return 0


if __name__ == "__main__":
    raise SystemExit(main())
