// Homework 5: function tests. You don't need to change this file. When a
// test fails, assert prints which line was false, e.g.:
//   Assertion failed: gcd(84, 36) == 12, file .../unit_tests.cpp, line 12
// Open the file at that line: you see which case it checks and which ones
// are still waiting.
#include <cassert>
#include <iostream>

#include "numbers.h"

int main() {
    assert(gcd(84, 36) == 12);
    assert(gcd(36, 84) == 12);
    assert(gcd(17, 5) == 1);
    assert(gcd(7, 0) == 7);
    assert(gcd(0, 5) == 5);

    assert(digit_sum(0) == 0);
    assert(digit_sum(7) == 7);
    assert(digit_sum(472) == 13);
    assert(digit_sum(2147483647) == 46);

    assert(!is_prime(0));
    assert(!is_prime(1));
    assert(is_prime(2));
    assert(is_prime(97));
    assert(!is_prime(91));

    std::cout << "All function tests passed.\n";
    return 0;
}
