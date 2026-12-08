// Homework 9: function tests. You don't need to change this file. When a
// test fails, assert prints which line was false.
#include <cassert>
#include <iostream>

#include "gradebook.h"

// Whether two doubles are nearly equal.
bool nearly_equal(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

int main() {
    gradebook::Grades grades{8, 10, 7, 9, 10};
    assert(nearly_equal(gradebook::average(grades, 5), 8.8));
    assert(gradebook::highest(grades, 5) == 10);
    assert(gradebook::lowest(grades, 5) == 7);
    assert(gradebook::find_grade(grades, 5, 9) == 3);
    assert(gradebook::find_grade(grades, 5, 6) == -1);
    gradebook::sort_grades(grades, 5);
    assert(grades[0] == 7 && grades[1] == 8 && grades[2] == 9 && grades[3] == 10 &&
           grades[4] == 10);

    assert(gradebook::is_name("Ona Petraite"));
    assert(gradebook::is_name("Žydrūnė"));
    assert(!gradebook::is_name(""));
    assert(!gradebook::is_name("   "));
    assert(!gradebook::is_name("R2D2"));
    assert(!gradebook::is_name("Ona 2"));

    assert(gradebook::initials("Ona Petraite") == "O. P.");
    assert(gradebook::initials("Ona") == "O.");
    assert(gradebook::initials("  Jonas   Jonaitis ") == "J. J.");
    assert(gradebook::initials("Ana Marija Petraite-Jonaitiene") == "A. M. P.");
    // Ž and Ą are 2 bytes each in UTF-8: both bytes belong to the initial.
    assert(gradebook::initials("Žydrūnė Ąžuolaitė") == "Ž. Ą.");
    assert(gradebook::initials("Ąžuolas") == "Ą.");

    std::cout << "All function tests passed.\n";
    return 0;
}
