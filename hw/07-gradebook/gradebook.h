// Homework 7: the gradebook module. Don't change the list of functions:
// unit_tests.cpp calls them. Turn the comments into Doxygen, like daytime.h
// in topic 7: the file and brief tags at the top, and for every function
// brief, param, return (if it returns something) and pre.
//
// TODO: Doxygen comments.
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <array>

namespace gradebook {

constexpr int MAX_GRADES = 30;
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

} // namespace gradebook

#endif
