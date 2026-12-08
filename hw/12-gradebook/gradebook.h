/*
 * Homework 12: the gradebook module. Replace the first part with your
 * gradebook.h from hw/11-gradebook and leave the new part as it is. Don't
 * change the list of functions: unit_tests.cpp calls them.
 *
 * TODO: the first part from hw/11.
 */
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <array>
#include <string>
#include <vector>

namespace gradebook {

constexpr int MAX_GRADES = 30;
using Grades = std::array<int, MAX_GRADES>;

void read_grades(Grades &grades, int count);
void print_grades(const Grades &grades, int count);
double average(const Grades &grades, int count);
int highest(const Grades &grades, int count);
int lowest(const Grades &grades, int count);
void sort_grades(Grades &grades, int count);
int find_grade(const Grades &grades, int count, int value);
void print_distribution(const Grades &grades, int count);
bool is_name(const std::string &name);
std::string initials(const std::string &name);

constexpr int MAX_STUDENTS = 10;

struct Student {
    std::string name;
    Grades grades{};
    int count = 0;
};

void read_student(Student &s);
double student_average(const Student &s);
void print_student(const Student &s);
int find_student(const Student students[], int n, const std::string &name);
void sort_by_name(Student students[], int n);
int best_student(const Student students[], int n);

inline constexpr const char *GRADEBOOK_FILE = "gradebook.txt";

enum class Error { ok, cannot_open, bad_format, too_many, write_failed };

std::string error_text(Error e);
Error save_students(const std::string &path, const Student students[], int n);
Error load_students(const std::string &path, Student students[], int max, int &n, int &line_no);

// -- New in topic 12 --

/**
 * A group of students with no MAX_STUDENTS limit: an array in dynamic memory.
 * A new Group is empty (nullptr, 0, 0). From this topic on find_student,
 * sort_by_name and best_student work with any n: their precondition no
 * longer has n <= MAX_STUDENTS.
 */
struct Group {
    Student *s = nullptr; /**< the students (new[]), or nullptr while the group is empty */
    int n = 0;            /**< how many students */
    int capacity = 0;     /**< how many fit in s before it has to grow */
};

/**
 * @brief Adds a copy of the student at the end. When there is no room, moves
 *        the students to a new array twice as big (new[], copy, delete[] the
 *        old one): 4, 8, 16, ...
 * @param g the group
 * @param s the student
 * @return true - added, false - out of memory (the group is unchanged)
 * @pre 0 <= g.n <= g.capacity
 */
bool group_add(Group &g, const Student &s);

/**
 * @brief Frees the group's memory (delete[]); the group is empty again.
 * @param g the group
 */
void group_free(Group &g);

/**
 * @brief One file line "Ona Petraite: 8 10 7" into s - the same rules as
 *        load_students.
 * @param line the line
 * @param s the student to write to
 * @return true - a good line, false - a bad format
 */
bool parse_student(const std::string &line, Student &s);

/**
 * @brief Loads all the students of a file into an empty group, with no
 *        MAX_STUDENTS limit.
 *
 * On an error g keeps what was read before the error: free it.
 *
 * @param path the file's path
 * @param g an empty group
 * @param line_no on an error - receives the number of the line it stopped at (from 1)
 * @return Error::ok, Error::cannot_open, Error::bad_format or
 *         Error::too_many (out of memory)
 * @pre g.n == 0
 */
Error group_load(const std::string &path, Group &g, int &line_no);

/**
 * @brief Saves the whole group to a file in the same format as save_students.
 * @param path the file's path
 * @param g the group
 * @return Error::ok, Error::cannot_open or Error::write_failed
 */
Error group_save(const std::string &path, const Group &g);

/**
 * @brief The same as group_load, only into a std::vector: push_back grows it,
 *        and it frees its memory by itself.
 * @param path the file's path
 * @param students an empty vector
 * @param line_no on an error - receives the number of the line it stopped at (from 1)
 * @return Error::ok, Error::cannot_open or Error::bad_format
 * @pre students is empty
 */
Error vector_load(const std::string &path, std::vector<Student> &students, int &line_no);

} // namespace gradebook

#endif
