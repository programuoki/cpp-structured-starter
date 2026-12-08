// Homework 9: the input test. You don't need to change this file. The input
// (tests/bad_input.in.txt) has unfit lines: your functions must refuse them
// and ask again.
#include <iomanip>
#include <iostream>
#include <string>

#include "input.h"

int main() {
    int a = read_int("Whole number: ");
    std::cout << "a = " << a << '\n';
    int b = read_int("Whole number: ");
    std::cout << "b = " << b << '\n';
    double x = read_double("Real number: ");
    std::cout << "x = " << std::fixed << std::setprecision(2) << x << '\n';
    std::string line = read_line("A line: ");
    std::cout << "line = \"" << line << "\"\n";
    std::string empty_line = read_line("May be empty: ");
    std::cout << "empty_line = \"" << empty_line << "\"\n";
    return 0;
}
