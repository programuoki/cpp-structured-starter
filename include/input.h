// input.h - safe input from the keyboard (std::cin).
//
// Use it from topic 2. In topic 9 you write this file yourself and see how
// it works inside.
//
// Each function shows the prompt and asks again until the input fits. If
// the input ends (end of file), the program exits with an error code.
#ifndef COURSE_INPUT_H
#define COURSE_INPUT_H

#include <string>

// A whole number, e.g. 42 or -7.
int read_int(const std::string &prompt);

// A real number with a dot, e.g. 7.5.
double read_double(const std::string &prompt);

// A whole line, without the line break. You use it from topic 9 (strings).
std::string read_line(const std::string &prompt);

#endif
