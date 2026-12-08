// Homework 12: copy your functions from hw/11-gradebook/gradebook.cpp here and
// write the new ones - for a group in dynamic memory.
//
// Every function first checks its precondition with assert.
// Delete the (void) lines once the function uses its parameters.
#include "gradebook.h"

#include <cassert>
#include <iostream>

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

std::string error_text(Error e) {
    // TODO
    (void)e;
    return "";
}

Error save_students(const std::string &path, const Student students[], int n) {
    // TODO
    (void)path;
    (void)students;
    (void)n;
    return Error::write_failed;
}

Error load_students(const std::string &path, Student students[], int max, int &n, int &line_no) {
    // TODO
    (void)path;
    (void)students;
    (void)max;
    (void)n;
    (void)line_no;
    return Error::cannot_open;
}

bool group_add(Group &g, const Student &s) {
    // TODO
    (void)g;
    (void)s;
    return false;
}

void group_free(Group &g) {
    // TODO
    (void)g;
}

bool parse_student(const std::string &line, Student &s) {
    // TODO
    (void)line;
    (void)s;
    return false;
}

Error group_load(const std::string &path, Group &g, int &line_no) {
    // TODO
    (void)path;
    (void)g;
    (void)line_no;
    return Error::cannot_open;
}

Error group_save(const std::string &path, const Group &g) {
    // TODO
    (void)path;
    (void)g;
    return Error::write_failed;
}

Error vector_load(const std::string &path, std::vector<Student> &students, int &line_no) {
    // TODO
    (void)path;
    (void)students;
    (void)line_no;
    return Error::cannot_open;
}

} // namespace gradebook
