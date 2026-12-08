// Homework 8: a precondition test. You don't need to change this file.
// pack(256, 0, 0) breaks the precondition, so the assert inside pack must
// stop the program.
#include <iostream>

#include "colors.h"

int main() {
    unsigned int c = pack(256, 0, 0);
    std::cout << "pack(256, 0, 0) = " << c << ": no assert stopped it.\n";
    return 0;
}
