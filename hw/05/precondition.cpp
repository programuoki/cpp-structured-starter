// Homework 5: a test of what gcd needs. You don't need to change this file.
// gcd(-1, 5) doesn't give gcd what it needs (a >= 0), so the assert inside
// gcd must stop the program. If it reaches the output line, the assert is
// missing.
#include <iostream>

#include "numbers.h"

int main() {
    int d = gcd(-1, 5);
    std::cout << "gcd(-1, 5) returned " << d << ": no assert stopped it.\n";
    return 0;
}
