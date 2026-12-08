// Homework 9: the gradebook module. Replace the first part with your
// gradebook.h from hw/07-gradebook (with Doxygen comments) and leave the new
// part as it is. Don't change the list of functions: unit_tests.cpp calls
// them.
//
// TODO: the Doxygen comments from hw/07.
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <array>
#include <string>

namespace gradebook {

constexpr int MAX_GRADES = 30;

// The grades; only the first count of them are used.
using Grades = std::array<int, MAX_GRADES>;

// Reads count grades, each from 1 to 10, and asks again when a grade is
// invalid. Before: 1 <= count <= MAX_GRADES.
void read_grades(Grades &grades, int count);

// Prints the grades on one line, separated by a space.
// Before: 0 <= count <= MAX_GRADES.
void print_grades(const Grades &grades, int count);

// The arithmetic mean. Before: 1 <= count <= MAX_GRADES.
double average(const Grades &grades, int count);

// The largest value. Before: 1 <= count <= MAX_GRADES.
int highest(const Grades &grades, int count);

// The smallest value. Before: 1 <= count <= MAX_GRADES.
int lowest(const Grades &grades, int count);

// Sorts in ascending order, by selection.
// Before: 0 <= count <= MAX_GRADES.
void sort_grades(Grades &grades, int count);

// Linear search: the index of the first such value, or -1.
// Before: 0 <= count <= MAX_GRADES.
int find_grade(const Grades &grades, int count, int value);

// Prints how many times each grade occurs (only the ones present).
// Before: 0 <= count <= MAX_GRADES, every grades[i] is from 1 to 10.
void print_distribution(const Grades &grades, int count);

// --- New in topic 9 ---

/**
 * @brief Whether the text will do as a full name.
 *
 * It will when it has at least one character that isn't a space and not a
 * single digit (std::isdigit).
 *
 * @param name the text to check
 * @return true - it will do, false - it won't
 */
bool is_name(const std::string &name);

/**
 * @brief Initials: the first letter of each word with a dot, separated by a
 *        space.
 *
 * "Ona Petraite" -> "O. P.". Words are separated by one or more spaces.
 * A letter in UTF-8 can take several bytes (Ž, Ą): copy the first byte and
 * all the continuation bytes right after it, that is, the ones with
 * (b & 0xC0u) == 0x80u ("Žydrūnė Ąžuolaitė" -> "Ž. Ą.").
 *
 * @param name the full name
 * @pre is_name(name)
 * @return the initials
 */
std::string initials(const std::string &name);

} // namespace gradebook

#endif
