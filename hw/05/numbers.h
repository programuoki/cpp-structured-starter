// Homework 5: the list of functions, with what each needs (Before) and what
// it promises (After). You don't need to change this file: write the
// functions in numbers.cpp. Topic 7 explains how .h files work.
#ifndef HW05_NUMBERS_H
#define HW05_NUMBERS_H

// The greatest common divisor, recursively (Euclid's algorithm).
// Before: a >= 0, b >= 0 and not both 0.
// After: the largest number that divides both a and b.
int gcd(int a, int b);

// The sum of the digits, recursively. Before: n >= 0. After: e.g. 472 -> 13.
int digit_sum(int n);

// Whether n is prime. Before: n >= 0. After: true if prime (0 and 1 are not).
bool is_prime(int n);

#endif
