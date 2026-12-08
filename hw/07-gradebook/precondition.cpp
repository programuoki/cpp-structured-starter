// Homework 7: a precondition test. You don't need to change this file.
// average(grades, 0) breaks the precondition (division by 0), so the
// assert inside average must stop the program.
#include <iomanip>
#include <iostream>

#include "gradebook.h"

int main() {
    gradebook::Grades grades = {8};
    double a = gradebook::average(grades, 0);
    std::cout << "average(grades, 0) = " << std::fixed << std::setprecision(2) << a
              << ": no assert stopped it.\n";
    return 0;
}
