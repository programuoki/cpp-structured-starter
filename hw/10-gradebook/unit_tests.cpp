// Homework 10: function tests. You don't need to change this file. When a
// test fails, assert prints which line was false.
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
    assert(!gradebook::is_name("R2D2"));
    assert(gradebook::initials("Ona Petraite") == "O. P.");

    gradebook::Student s[] = {
        {"Ona Petraite", {8, 10, 7}, 3},
        {"Jonas Jonaitis", {6, 7}, 2},
        {"Agne Kazlauskaite", {9, 9}, 2},
        {"Bronius Brazinskas", {10, 8, 9, 10}, 4},
    };
    assert(nearly_equal(gradebook::student_average(s[0]), 25.0 / 3));
    assert(nearly_equal(gradebook::student_average(s[3]), 9.25));
    assert(gradebook::find_student(s, 4, "Jonas Jonaitis") == 1);
    assert(gradebook::find_student(s, 4, "Jonas") == -1);
    assert(gradebook::find_student(s, 0, "Ona Petraite") == -1);
    assert(gradebook::best_student(s, 4) == 3);
    assert(gradebook::best_student(s, 1) == 0);

    gradebook::sort_by_name(s, 4);
    assert(s[0].name == "Agne Kazlauskaite");
    assert(s[1].name == "Bronius Brazinskas");
    assert(s[2].name == "Jonas Jonaitis");
    assert(s[3].name == "Ona Petraite");
    // The grades travel with the name.
    assert(s[3].count == 3 && s[3].grades[1] == 10);
    assert(s[2].count == 2 && s[2].grades[0] == 6);
    assert(gradebook::find_student(s, 4, "Jonas Jonaitis") == 2);
    assert(gradebook::best_student(s, 4) == 1);

    // Equal averages: the first one.
    gradebook::Student equal[] = {{"Ruta Rimke", {9}, 1}, {"Ieva Ivanauske", {9}, 1}};
    assert(gradebook::best_student(equal, 2) == 0);

    std::cout << "All function tests passed.\n";
    return 0;
}
