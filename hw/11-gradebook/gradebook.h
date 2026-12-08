// Homework 11: the gradebook module. Replace the first part with your
// gradebook.h from hw/10-gradebook and leave the new part as it is. Don't
// change the list of functions: unit_tests.cpp calls them.
//
// TODO: the first part from hw/10.
#ifndef GRADEBOOK_H
#define GRADEBOOK_H

#include <array>
#include <string>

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

// -- New in topic 10 --

/** The most students the gradebook holds. */
constexpr int MAX_STUDENTS = 10;

/** One student: the name and their grades. */
struct Student {
    std::string name; /**< first name and surname */
    Grades grades{};  /**< grades from 1 to 10 */
    int count = 0;    /**< how many grades, from 1 to MAX_GRADES */
};

/**
 * @brief Reads a student: the name (until is_name returns true), the number
 *        of grades (from 1 to MAX_GRADES) and the grades.
 *
 * Asks with the same words as topic 9's main: "Full name: ",
 * "How many grades? " and read_grades.
 *
 * @param s the student to write to
 */
void read_student(Student &s);

/**
 * @brief The average of the student's grades.
 * @param s the student
 * @return average(s.grades, s.count)
 * @pre 1 <= s.count <= MAX_GRADES
 */
double student_average(const Student &s);

/**
 * @brief Prints the student on one line:
 *        "Ona Petraite (O. P.), average 8.33: 8 10 7".
 * @param s the student
 * @pre 1 <= s.count <= MAX_GRADES
 */
void print_student(const Student &s);

/**
 * @brief Finds a student by the exact name (==).
 * @param students the array of students
 * @param n how many there are
 * @param name the full name to look for
 * @return the index of the first one found, or -1
 * @pre 0 <= n <= MAX_STUDENTS
 */
int find_student(const Student students[], int n, const std::string &name);

/**
 * @brief Sorts the students by name, in the order of std::string's <, by
 *        selection.
 * @param students the array of students
 * @param n how many there are
 * @pre 0 <= n <= MAX_STUDENTS
 */
void sort_by_name(Student students[], int n);

/**
 * @brief The student with the highest average.
 * @param students the array of students
 * @param n how many there are
 * @return their index; when several are equal, the first one's
 * @pre 1 <= n <= MAX_STUDENTS
 */
int best_student(const Student students[], int n);

// -- New in topic 11 --

/** The file that holds the gradebook (in the program's folder). */
inline constexpr const char *GRADEBOOK_FILE = "gradebook.txt";

/** How the work with the file ended. */
enum class Error {
    ok,          /**< it worked */
    cannot_open, /**< the file couldn't be opened */
    bad_format,  /**< a line isn't "Name Surname: 8 10 7" */
    too_many,    /**< the file has more students than fit */
    write_failed /**< an error happened while writing */
};

/**
 * @brief A description of the error code for a person.
 * @param e the error code
 * @return "ok", "cannot open the file", "bad line format",
 *         "too many students" or "write failed"
 */
std::string error_text(Error e);

/**
 * @brief Saves the students to a file, one per line: "Ona Petraite: 8 10 7".
 *
 * The file is written from scratch (std::ofstream). After close() checks the
 * stream: a failed write or close is Error::write_failed.
 *
 * @param path the file's path
 * @param students the array of students
 * @param n how many there are
 * @return Error::ok, Error::cannot_open or Error::write_failed
 * @pre 0 <= n <= MAX_STUDENTS
 */
Error save_students(const std::string &path, const Student students[], int n);

/**
 * @brief Loads the students from a file that save_students wrote.
 *
 * Reads it line by line with std::getline. Each line: the name (up to the
 * first ':', is_name returns true), then 1 to MAX_GRADES grades from 1 to
 * 10, separated by spaces. Any other line (an empty one and "8,5" too) is
 * Error::bad_format. An empty file is Error::ok and n = 0.
 *
 * @param path the file's path
 * @param students the array to write to
 * @param max the most students that fit in students
 * @param n receives how many students were read (on an error - up to it)
 * @param line_no on an error - receives the number of the line it stopped at (from 1)
 * @return Error::ok, Error::cannot_open, Error::bad_format or Error::too_many
 * @pre 1 <= max <= MAX_STUDENTS
 */
Error load_students(const std::string &path, Student students[], int max, int &n, int &line_no);

} // namespace gradebook

#endif
