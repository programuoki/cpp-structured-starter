// Runs read_int, read_double and read_line on prepared input.
#include <iomanip>
#include <iostream>
#include <string>

#include "input.h"

int main() {
    int count = read_int("How many? ");
    std::cout << "count=" << count << '\n';
    int negative = read_int("Negative? ");
    std::cout << "negative=" << negative << '\n';
    double grade = read_double("Grade? ");
    std::cout << std::fixed << std::setprecision(2) << "grade=" << grade << '\n';
    std::string name = read_line("Name? ");
    std::cout << "name=[" << name << "]\n";
    name = read_line("Empty? ");
    std::cout << "empty=[" << name << "]\n";
    return 0;
}
