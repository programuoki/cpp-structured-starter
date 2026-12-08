// Homework 10: copy your functions from hw/09-gradebook/gradebook.cpp here and
// write the new ones - with Student.
//
// Every function first checks its precondition with assert.
// Delete the (void) lines once the function uses its parameters.
#include "gradebook.h"

#include <cassert>
#include <iostream>
#include <string>

#include "input.h"

namespace gradebook {

void read_grades(Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
}

void print_grades(const Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
}

double average(const Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
    return 0.0;
}

int highest(const Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
    return 0;
}

int lowest(const Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
    return 0;
}

void sort_grades(Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
}

int find_grade(const Grades &grades, int count, int value) {
    // TODO
    (void)grades;
    (void)count;
    (void)value;
    return 0;
}

void print_distribution(const Grades &grades, int count) {
    // TODO
    (void)grades;
    (void)count;
}

bool is_name(const std::string &name) {
    // TODO
    (void)name;
    return false;
}

std::string initials(const std::string &name) {
    // TODO
    (void)name;
    return "";
}

void read_student(Student &s) {
    // TODO
    (void)s;
}

double student_average(const Student &s) {
    // TODO
    (void)s;
    return 0.0;
}

void print_student(const Student &s) {
    // TODO
    (void)s;
}

int find_student(const Student students[], int n, const std::string &name) {
    // TODO
    (void)students;
    (void)n;
    (void)name;
    return 0;
}

void sort_by_name(Student students[], int n) {
    // TODO
    (void)students;
    (void)n;
}

int best_student(const Student students[], int n) {
    // TODO
    (void)students;
    (void)n;
    return 0;
}

} // namespace gradebook
