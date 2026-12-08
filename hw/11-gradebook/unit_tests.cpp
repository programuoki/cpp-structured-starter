// Homework 11: function tests. You don't need to change this file. When a
// test fails, assert prints which line was false. The tests create files
// hw11_*.txt in the folder they run in and delete them.
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "gradebook.h"

namespace {

const std::string TEST_FILE = "hw11_test.txt";

// Whether two doubles are nearly equal.
bool nearly_equal(double a, double b) {
    return a - b < 0.000001 && b - a < 0.000001;
}

// Writes text to TEST_FILE.
void write_text(const std::string &text) {
    std::ofstream out(TEST_FILE);
    assert(out.is_open());
    out << text;
    out.close();
    assert(out);
}

// load_students from a file with the given text.
gradebook::Error load_text(const std::string &text, int max, int &n, int &line_no) {
    static gradebook::Student s[gradebook::MAX_STUDENTS];
    write_text(text);
    return gradebook::load_students(TEST_FILE, s, max, n, line_no);
}

} // namespace

int main() {
    using gradebook::Error;

    gradebook::Grades grades = {8, 10, 7, 9, 10};
    assert(nearly_equal(gradebook::average(grades, 5), 8.8));
    gradebook::Student a[] = {{"Ona Petraite", {8, 10, 7}, 3}, {"Jonas Jonaitis", {6, 7}, 2}};
    assert(gradebook::find_student(a, 2, "Jonas Jonaitis") == 1);

    assert(gradebook::error_text(Error::ok) == "ok");
    assert(gradebook::error_text(Error::cannot_open) == "cannot open the file");
    assert(gradebook::error_text(Error::bad_format) == "bad line format");
    assert(gradebook::error_text(Error::too_many) == "too many students");
    assert(gradebook::error_text(Error::write_failed) == "write failed");

    // Save and load.
    assert(gradebook::save_students(TEST_FILE, a, 2) == Error::ok);
    std::ifstream in(TEST_FILE);
    assert(in.is_open());
    std::string line;
    assert(std::getline(in, line) && line == "Ona Petraite: 8 10 7");
    assert(std::getline(in, line) && line == "Jonas Jonaitis: 6 7");
    assert(!std::getline(in, line));
    in.close();

    gradebook::Student b[gradebook::MAX_STUDENTS];
    int n = -1;
    int line_no = -1;
    assert(gradebook::load_students(TEST_FILE, b, gradebook::MAX_STUDENTS, n, line_no) ==
           Error::ok);
    assert(n == 2);
    assert(b[0].name == "Ona Petraite" && b[0].count == 3 && b[0].grades[2] == 7);
    assert(b[1].name == "Jonas Jonaitis" && b[1].count == 2 && b[1].grades[0] == 6);

    // An empty gradebook is an empty file.
    assert(gradebook::save_students(TEST_FILE, a, 0) == Error::ok);
    assert(gradebook::load_students(TEST_FILE, b, gradebook::MAX_STUDENTS, n, line_no) ==
               Error::ok &&
           n == 0);

    // The last line without \n.
    assert(load_text("Ona Petraite: 8 10", gradebook::MAX_STUDENTS, n, line_no) == Error::ok &&
           n == 1);

    // No such file; no such folder.
    std::filesystem::remove("hw11_missing.txt");
    assert(gradebook::load_students("hw11_missing.txt", b, gradebook::MAX_STUDENTS, n, line_no) ==
           Error::cannot_open);
    assert(gradebook::save_students("hw11_no_such_folder/x.txt", a, 2) == Error::cannot_open);

    // Bad format: which line, and how many were read before it.
    std::string too_many_grades = "Jonas Jonaitis:";
    for (int i = 0; i <= gradebook::MAX_GRADES; i++) {
        too_many_grades += " 8";
    }
    const std::string good = "Ona Petraite: 8 10 7\n";
    const std::string bad[] = {
        "Jonas Jonaitis 6 7\n",   // no ':'
        "Jonas Jonaitis: 6 11\n", // a grade > 10
        "Jonas Jonaitis: 0 7\n",  // a grade < 1
        "Jonas Jonaitis: 8,5\n",  // a comma
        "Jonas Jonaitis: 7 x\n",  // not a number
        "Jonas Jonaitis:\n",      // no grades
        ": 8 9\n",                // no name
        "R2D2: 8\n",              // is_name is false
        "\n",                     // an empty line
        too_many_grades + "\n",   // more than MAX_GRADES grades
    };
    for (const std::string &line_text : bad) {
        n = -1;
        line_no = -1;
        assert(load_text(good + line_text, gradebook::MAX_STUDENTS, n, line_no) ==
               Error::bad_format);
        assert(line_no == 2 && n == 1);
    }

    // Too many students.
    assert(load_text("Ona Petraite: 8\nJonas Jonaitis: 7\nAgne Kazlauskaite: 9\n", 2, n, line_no) ==
           Error::too_many);
    assert(line_no == 3 && n == 2);

    std::filesystem::remove(TEST_FILE);
    std::cout << "All function tests passed.\n";
    return 0;
}
