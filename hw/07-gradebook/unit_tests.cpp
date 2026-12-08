// Homework 7: function tests. You don't need to change this file. They call
// your functions through gradebook.h, so they build only while the list of
// functions is as given. When a test fails, assert prints which line was
// false, e.g.:
//   Assertion failed: gradebook::highest(grades, 5) == 10,
//   file .../unit_tests.cpp, line 24
#include <cassert>
#include <iostream>

#include "gradebook.h"

namespace {

// Whether two doubles are nearly equal.
bool nearly_equal(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

} // namespace

int main() {
    gradebook::Grades grades = {8, 10, 7, 9, 10};
    assert(nearly_equal(gradebook::average(grades, 5), 8.8));
    assert(gradebook::highest(grades, 5) == 10);
    assert(gradebook::lowest(grades, 5) == 7);
    assert(gradebook::find_grade(grades, 5, 9) == 3);
    assert(gradebook::find_grade(grades, 5, 10) == 1);
    assert(gradebook::find_grade(grades, 5, 6) == -1);

    gradebook::sort_grades(grades, 5);
    assert(grades[0] == 7 && grades[1] == 8 && grades[2] == 9 && grades[3] == 10 &&
           grades[4] == 10);

    gradebook::Grades one = {4};
    assert(nearly_equal(gradebook::average(one, 1), 4.0));
    assert(gradebook::highest(one, 1) == 4);
    assert(gradebook::lowest(one, 1) == 4);
    assert(gradebook::find_grade(one, 1, 4) == 0);

    std::cout << "All function tests passed.\n";
    return 0;
}
