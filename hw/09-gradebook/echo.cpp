// Homework 9: the echo test. You don't need to change this file. The test
// runs the program with INPUT_ECHO=1: your read_line and read_int must show
// what they read.
#include <iostream>
#include <string>

#include "input.h"

int main() {
    std::string text = read_line("Line: ");
    std::cout << "Got: " << text << '\n';
    int x = read_int("Number: ");
    std::cout << "Got: " << x << '\n';
    return 0;
}
