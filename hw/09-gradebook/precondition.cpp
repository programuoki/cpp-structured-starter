// Homework 9: a precondition test. You don't need to change this file.
// "R2D2" is not a name, so initials breaks its precondition is_name(name)
// and the assert inside initials must stop the program.
#include <iostream>

#include "gradebook.h"

int main() {
    std::string out = gradebook::initials("R2D2");
    std::cout << "initials(\"R2D2\") = \"" << out << "\": no assert stopped it.\n";
    return 0;
}
