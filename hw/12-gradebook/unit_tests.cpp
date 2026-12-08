// Homework 12: function tests. You don't need to change this file. When a
// test fails, assert prints which line was false. GitHub CI runs them with
// AddressSanitizer: memory that isn't freed is an error too.
#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "gradebook.h"

using gradebook::Error;
using gradebook::Group;
using gradebook::Student;

const std::string TEST_FILE = "hw12_test.txt";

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

int main() {
    gradebook::Grades grades{8, 10, 7, 9, 10};
    assert(nearly_equal(gradebook::average(grades, 5), 8.8));

    Group g;
    assert(g.s == nullptr && g.n == 0 && g.capacity == 0);

    // 25 students - more than MAX_STUDENTS, in reverse order:
    // "Student Y", "Student X", ..., "Student A".
    for (int i = 0; i < 25; i++) {
        Student s;
        s.name = "Student ";
        s.name += static_cast<char>('Y' - i);
        s.count = 1;
        s.grades[0] = 1 + i % 10;
        assert(gradebook::group_add(g, s));
        assert(g.n == i + 1 && g.capacity >= g.n);
    }
    assert(g.capacity == 32); // 4, 8, 16, 32
    assert(g.s[0].name == "Student Y");
    assert(g.s[24].name == "Student A" && g.s[24].grades[0] == 5);

    // The old functions without the MAX_STUDENTS limit.
    gradebook::sort_by_name(g.s, g.n);
    assert(g.s[0].name == "Student A");
    assert(g.s[17].name == "Student R");
    assert(gradebook::find_student(g.s, g.n, "Student T") == 19);
    // P and F have 10; after sorting F is first.
    assert(gradebook::best_student(g.s, g.n) == 5);

    // Save and load 25.
    assert(gradebook::group_save(TEST_FILE, g) == Error::ok);
    Group h;
    int line_no = -1;
    assert(gradebook::group_load(TEST_FILE, h, line_no) == Error::ok);
    assert(h.n == 25);
    assert(h.s[24].name == "Student Y" && h.s[5].grades[0] == 10);
    gradebook::group_free(h);
    assert(h.s == nullptr && h.n == 0 && h.capacity == 0);
    gradebook::group_free(g);
    assert(g.s == nullptr && g.n == 0 && g.capacity == 0);

    // The same file into a std::vector.
    std::vector<Student> v;
    assert(gradebook::vector_load(TEST_FILE, v, line_no) == Error::ok);
    assert(v.size() == 25);
    assert(v[0].name == "Student A" && v[24].name == "Student Y");

    // One line.
    Student s;
    assert(gradebook::parse_student("Ona Petraite: 8 10 7\n", s));
    assert(s.name == "Ona Petraite" && s.count == 3 && s.grades[1] == 10);
    assert(gradebook::parse_student("Ona Petraite: 9", s) && s.count == 1);
    assert(!gradebook::parse_student("Ona Petraite: 8,5\n", s));
    assert(!gradebook::parse_student("Ona Petraite 8\n", s));
    assert(!gradebook::parse_student("Ona Petraite: 11\n", s));
    assert(!gradebook::parse_student("\n", s));

    // Errors: no file; a bad line 2 - 1 stays in the group and must be freed.
    std::filesystem::remove("hw12_missing.txt");
    assert(gradebook::group_load("hw12_missing.txt", h, line_no) == Error::cannot_open);
    assert(h.n == 0);
    write_text("Ona Petraite: 8\nJonas Jonaitis: 11\n");
    assert(gradebook::group_load(TEST_FILE, h, line_no) == Error::bad_format);
    assert(line_no == 2 && h.n == 1);
    gradebook::group_free(h);
    std::vector<Student> w;
    assert(gradebook::vector_load(TEST_FILE, w, line_no) == Error::bad_format);
    assert(line_no == 2 && w.size() == 1);

    std::filesystem::remove(TEST_FILE);
    std::cout << "All function tests passed.\n";
    return 0;
}
