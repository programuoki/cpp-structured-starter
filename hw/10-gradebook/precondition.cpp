// Homework 10: a precondition test. You don't need to change this file.
// best_student(students, 0) breaks the precondition n >= 1 (nothing to
// choose from), so the assert inside best_student must stop the program.
#include <iostream>

#include "gradebook.h"

int main() {
    gradebook::Student students[1] = {{"Ona Petraite", {8}, 1}};
    int i = gradebook::best_student(students, 0);
    std::cout << "best_student(students, 0) = " << i << ": no assert stopped it.\n";
    return 0;
}
