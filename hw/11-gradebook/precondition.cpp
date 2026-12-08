// Homework 11: a precondition test. You don't need to change this file.
// save_students("hw11_precondition.txt", students, -1) breaks the
// precondition n >= 0, so the assert inside save_students must stop the
// program.
#include <iostream>

#include "gradebook.h"

int main() {
    gradebook::Student students[1] = {{"Ona Petraite", {8}, 1}};
    gradebook::Error e = gradebook::save_students("hw11_precondition.txt", students, -1);
    std::cout << "save_students(..., -1) = " << static_cast<int>(e) << ": no assert stopped it.\n";
    return 0;
}
