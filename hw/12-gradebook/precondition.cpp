// Homework 12: a precondition test. You don't need to change this file.
// group_load into a group that isn't empty breaks the precondition
// g.n == 0, so the assert inside group_load must stop the program.
#include <iostream>

#include "gradebook.h"

int main() {
    gradebook::Student one[1];
    one[0].name = "Ona Petraite";
    one[0].grades[0] = 8;
    one[0].count = 1;
    gradebook::Group g{one, 1, 1};
    int line_no = 0;
    gradebook::Error e = gradebook::group_load("hw12_no_such_file.txt", g, line_no);
    std::cout << "group_load into a group with n = 1 returned \"" << gradebook::error_text(e)
              << "\": no assert stopped it.\n";
    return 0;
}
